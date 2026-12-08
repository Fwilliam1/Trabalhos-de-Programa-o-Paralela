#include "ImageProcessorWrapper.h"
#include <vcclr.h>
using namespace System::Drawing::Imaging;
using namespace System::Drawing::Drawing2D;
using namespace System::Runtime::InteropServices;
// Converte qualquer imagem aceita pelo Windows para o formato BGRA padronizado.
Bitmap^ ImageProcessorWrapper::Normalize(Image^ image) {
    if (image == nullptr) throw gcnew ArgumentNullException("image");
    Bitmap^ result = gcnew Bitmap(image->Width, image->Height, PixelFormat::Format32bppArgb);
    try {
        Graphics^ graphics = Graphics::FromImage(result);
        try {
            graphics->CompositingMode = CompositingMode::SourceCopy;
            graphics->DrawImage(image, Rectangle(0,0,result->Width,result->Height),
                                0,0,image->Width,image->Height,GraphicsUnit::Pixel);
        } finally { delete graphics; }
    } catch (Exception^) { delete result; throw; }
    return result;
}
// Copia linha por linha: Stride pode incluir padding ou ser negativo.
array<Byte>^ ImageProcessorWrapper::ReadPixels(Bitmap^ bitmap) {
    int w=bitmap->Width, h=bitmap->Height;
    if (static_cast<long long>(w)*h > Int32::MaxValue/4) throw gcnew ArgumentException("Image too large");
    int row=w*4;
    array<Byte>^ bytes=gcnew array<Byte>(row*h);
    BitmapData^ data=bitmap->LockBits(Rectangle(0,0,w,h),ImageLockMode::ReadOnly,PixelFormat::Format32bppArgb);
    try {
        for(int y=0;y<h;++y) Marshal::Copy(IntPtr::Add(data->Scan0,y*data->Stride),bytes,y*row,row);
    } finally { bitmap->UnlockBits(data); }
    return bytes;
}
// Reconstrui um Bitmap para exibir o resultado no PictureBox.
Bitmap^ ImageProcessorWrapper::ToBitmap(array<Byte>^ pixels,int w,int h) {
    Bitmap^ bitmap=gcnew Bitmap(w,h,PixelFormat::Format32bppArgb);
    try {
        BitmapData^ data=bitmap->LockBits(Rectangle(0,0,w,h),ImageLockMode::WriteOnly,PixelFormat::Format32bppArgb);
        try {
            for(int y=0;y<h;++y) Marshal::Copy(pixels,y*w*4,IntPtr::Add(data->Scan0,y*data->Stride),w*4);
        } finally { bitmap->UnlockBits(data); }
    } catch(Exception^) { delete bitmap; throw; }
    return bitmap;
}
// Ponte entre arrays gerenciados (.NET) e ponteiros do C++ nativo.
array<Byte>^ ImageProcessorWrapper::Apply(array<Byte>^ input, int w, int h,
    int filter, int mode, int threads, double% elapsed, float% kernel)
{
    if (input == nullptr || w <= 0 || h <= 0 ||
        static_cast<long long>(w) * h * 4 != input->LongLength || mode < 0 || mode > 2)
        throw gcnew ArgumentException("Imagem ou modo invalido");

    array<Byte>^ output = gcnew array<Byte>(input->Length);
    // pin_ptr evita que o coletor de lixo mova os arrays durante a chamada nativa.
    pin_ptr<Byte> src = &input[0];
    pin_ptr<Byte> dst = &output[0];
    unsigned char* inputPtr = src;
    unsigned char* outputPtr = dst;
    char error[1024] = {};
    double ms = 0;
    float k = 0;
    int status;

    if (mode == 2)
    {
        // P/Invoke resolve a DLL neste momento, nao na abertura da janela.
        status = RunCuda(IntPtr(inputPtr), IntPtr(outputPtr), w, h, filter,
                         IntPtr(&ms), IntPtr(&k), IntPtr(error), UIntPtr(1024u));
    }
    else
    {
        unsigned count = 1;
        if (mode == 1) count = static_cast<unsigned>(threads);
        status = cpuApply(inputPtr, outputPtr, w, h, filter, count, &ms, error, sizeof(error));
    }
    if (status != 0) throw gcnew InvalidOperationException(gcnew String(error));
    elapsed = ms;
    kernel = k;
    return output;
}

String^ ImageProcessorWrapper::PrepareCuda()
{
    char name[256] = {};
    char error[1024] = {};
    if (InitCuda(IntPtr(name), UIntPtr(256u), IntPtr(error), UIntPtr(1024u)) != 0)
        throw gcnew InvalidOperationException(gcnew String(error));
    return gcnew String(name);
}
