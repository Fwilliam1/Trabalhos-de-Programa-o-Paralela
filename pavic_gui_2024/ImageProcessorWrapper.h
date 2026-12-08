#pragma once
#include "cpuProcessor.h"
using namespace System::Runtime::InteropServices;
using namespace System;
using namespace System::Drawing;
public ref class ImageProcessorWrapper abstract sealed {
private:
    // A DLL CUDA so e carregada quando uma destas funcoes e chamada.
    [DllImport("PavicCuda.dll", EntryPoint="cudaApply", CallingConvention=System::Runtime::InteropServices::CallingConvention::Cdecl, ExactSpelling=true)]
    static int RunCuda(IntPtr input, IntPtr output, int width, int height, int filter,
                       IntPtr elapsed, IntPtr kernel, IntPtr error, UIntPtr errorSize);
    [DllImport("PavicCuda.dll", EntryPoint="cudaPrepare", CallingConvention=System::Runtime::InteropServices::CallingConvention::Cdecl, ExactSpelling=true)]
    static int InitCuda(IntPtr name, UIntPtr nameSize, IntPtr error, UIntPtr errorSize);
public:
    static Bitmap^ Normalize(Image^ image);
    static array<Byte>^ ReadPixels(Bitmap^ bitmap);
    static Bitmap^ ToBitmap(array<Byte>^ pixels, int width, int height);
    static array<Byte>^ Apply(array<Byte>^ input, int width, int height, int filter, int mode,
                              int threads, double% elapsed, float% kernel);
    static String^ PrepareCuda();
};
