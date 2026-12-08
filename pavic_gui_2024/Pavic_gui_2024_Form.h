#pragma once
#include "ImageProcessorWrapper.h"
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Globalization;
using namespace System::IO;
using namespace System::Text;

namespace pavicgui2024
{
public ref class Pavic_gui_2024_Form : public Form
{
private:
    Bitmap^ original;
    StringBuilder^ csv;
    // Controles declarados individualmente, como no projeto-base.
    Button^ bt_open;
    Button^ bt_copy;
    Button^ bt_close;
    Button^ bt_exit;
    Button^ bt_filter_bw;
    Button^ bt_filter_Sepia;
    Button^ bt_filter_Sepia_MultiThread;
    Button^ btCuda;
    Button^ bt_negative;
    Button^ bt_negative_multi;
    Button^ bt_negative_cuda;
    Button^ bt_compare;
    Button^ bt_filter_Sepia_top;
    Button^ bt_filter_Sepia_botton;
    Button^ bt_filter_Sepia_left;
    Button^ button1;
    Button^ bt_filter_Sepia_Thread;
    Button^ bt_single;
    Button^ bt_multi;
    Button^ bt_gpu;
    Button^ bt_pipeline;
    Button^ bt_export;
    Button^ bt_close_copy;
    Button^ bt_close_output;
    PictureBox^ pbox_input;
    PictureBox^ pbox_copy;
    PictureBox^ pbox_multi;
    PictureBox^ pbox_output;
    Label^ lb_timer;
    TextBox^ textB_Time;
    ComboBox^ comboFilter;
    NumericUpDown^ threads;
    NumericUpDown^ repetitions;
    Label^ lb_single;
    Label^ lb_multi;
    Label^ lb_gpu;
    Label^ lb_original;

public:
    Pavic_gui_2024_Form()
    {
        original = nullptr;
        csv = gcnew StringBuilder();
        csv->AppendLine("filtro;modo;largura;altura;threads;repeticoes;tempo_medio_ms;kernel_medio_ms");
        InitializeComponent();
    }

protected:
    ~Pavic_gui_2024_Form()
    {
        ClearImages();
    }

private:
    // Cada botao recebe localizacao, dimensao e um evento Click explicitos.
    void InitializeComponent()
    {
        this->Text = "PAVIC / IMPACT LAB - Programacao Paralela";
        this->ClientSize = System::Drawing::Size(1200, 740);
        this->AutoScroll = true;
        this->StartPosition = FormStartPosition::CenterScreen;
        this->SuspendLayout();
        bt_open = gcnew Button();
        bt_open->Name = "bt_open";
        bt_open->Text = "Abrir";
        bt_open->Location = Point(12, 12);
        bt_open->Size = System::Drawing::Size(184, 30);
        bt_open->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_open_Click);
        this->Controls->Add(bt_open);

        bt_copy = gcnew Button();
        bt_copy->Name = "bt_copy";
        bt_copy->Text = "Copiar";
        bt_copy->Location = Point(202, 12);
        bt_copy->Size = System::Drawing::Size(184, 30);
        bt_copy->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_copy_Click);
        this->Controls->Add(bt_copy);

        bt_close = gcnew Button();
        bt_close->Name = "bt_close";
        bt_close->Text = "Fechar imagem";
        bt_close->Location = Point(392, 12);
        bt_close->Size = System::Drawing::Size(184, 30);
        bt_close->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_close_Click);
        this->Controls->Add(bt_close);

        bt_exit = gcnew Button();
        bt_exit->Name = "bt_exit";
        bt_exit->Text = "Sair";
        bt_exit->Location = Point(582, 12);
        bt_exit->Size = System::Drawing::Size(184, 30);
        bt_exit->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_exit_Click);
        this->Controls->Add(bt_exit);

        bt_filter_bw = gcnew Button();
        bt_filter_bw->Name = "bt_filter_bw";
        bt_filter_bw->Text = "Cinza CPU";
        bt_filter_bw->Location = Point(12, 46);
        bt_filter_bw->Size = System::Drawing::Size(184, 30);
        bt_filter_bw->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_filter_bw_Click);
        this->Controls->Add(bt_filter_bw);

        bt_filter_Sepia = gcnew Button();
        bt_filter_Sepia->Name = "bt_filter_Sepia";
        bt_filter_Sepia->Text = "Sepia CPU";
        bt_filter_Sepia->Location = Point(202, 46);
        bt_filter_Sepia->Size = System::Drawing::Size(184, 30);
        bt_filter_Sepia->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_filter_Sepia_Click);
        this->Controls->Add(bt_filter_Sepia);

        bt_filter_Sepia_MultiThread = gcnew Button();
        bt_filter_Sepia_MultiThread->Name = "bt_filter_Sepia_MultiThread";
        bt_filter_Sepia_MultiThread->Text = "Sepia MultiThread";
        bt_filter_Sepia_MultiThread->Location = Point(392, 46);
        bt_filter_Sepia_MultiThread->Size = System::Drawing::Size(184, 30);
        bt_filter_Sepia_MultiThread->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_filter_Sepia_MultiThread_Click);
        this->Controls->Add(bt_filter_Sepia_MultiThread);

        btCuda = gcnew Button();
        btCuda->Name = "btCuda";
        btCuda->Text = "Sepia CUDA";
        btCuda->Location = Point(582, 46);
        btCuda->Size = System::Drawing::Size(184, 30);
        btCuda->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::btCuda_Click);
        this->Controls->Add(btCuda);

        bt_negative = gcnew Button();
        bt_negative->Name = "bt_negative";
        bt_negative->Text = "Negativo CPU";
        bt_negative->Location = Point(12, 80);
        bt_negative->Size = System::Drawing::Size(184, 30);
        bt_negative->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_negative_Click);
        this->Controls->Add(bt_negative);

        bt_negative_multi = gcnew Button();
        bt_negative_multi->Name = "bt_negative_multi";
        bt_negative_multi->Text = "Negativo MultiThread";
        bt_negative_multi->Location = Point(202, 80);
        bt_negative_multi->Size = System::Drawing::Size(184, 30);
        bt_negative_multi->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_negative_multi_Click);
        this->Controls->Add(bt_negative_multi);

        bt_negative_cuda = gcnew Button();
        bt_negative_cuda->Name = "bt_negative_cuda";
        bt_negative_cuda->Text = "Negativo CUDA";
        bt_negative_cuda->Location = Point(392, 80);
        bt_negative_cuda->Size = System::Drawing::Size(184, 30);
        bt_negative_cuda->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_negative_cuda_Click);
        this->Controls->Add(bt_negative_cuda);

        bt_compare = gcnew Button();
        bt_compare->Name = "bt_compare";
        bt_compare->Text = "Comparar 3 modos";
        bt_compare->Location = Point(582, 80);
        bt_compare->Size = System::Drawing::Size(184, 30);
        bt_compare->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_compare_Click);
        this->Controls->Add(bt_compare);

        bt_filter_Sepia_top = gcnew Button();
        bt_filter_Sepia_top->Name = "bt_filter_Sepia_top";
        bt_filter_Sepia_top->Text = "Sepia superior";
        bt_filter_Sepia_top->Location = Point(12, 114);
        bt_filter_Sepia_top->Size = System::Drawing::Size(184, 30);
        bt_filter_Sepia_top->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_filter_Sepia_top_Click);
        this->Controls->Add(bt_filter_Sepia_top);

        bt_filter_Sepia_botton = gcnew Button();
        bt_filter_Sepia_botton->Name = "bt_filter_Sepia_botton";
        bt_filter_Sepia_botton->Text = "Sepia inferior";
        bt_filter_Sepia_botton->Location = Point(202, 114);
        bt_filter_Sepia_botton->Size = System::Drawing::Size(184, 30);
        bt_filter_Sepia_botton->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_filter_Sepia_botton_Click);
        this->Controls->Add(bt_filter_Sepia_botton);

        bt_filter_Sepia_left = gcnew Button();
        bt_filter_Sepia_left->Name = "bt_filter_Sepia_left";
        bt_filter_Sepia_left->Text = "Sepia esquerda";
        bt_filter_Sepia_left->Location = Point(392, 114);
        bt_filter_Sepia_left->Size = System::Drawing::Size(184, 30);
        bt_filter_Sepia_left->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_filter_Sepia_left_Click);
        this->Controls->Add(bt_filter_Sepia_left);

        button1 = gcnew Button();
        button1->Name = "button1";
        button1->Text = "Sepia direita";
        button1->Location = Point(582, 114);
        button1->Size = System::Drawing::Size(184, 30);
        button1->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::button1_Click);
        this->Controls->Add(button1);

        bt_filter_Sepia_Thread = gcnew Button();
        bt_filter_Sepia_Thread->Name = "bt_filter_Sepia_Thread";
        bt_filter_Sepia_Thread->Text = "Sepia Thread";
        bt_filter_Sepia_Thread->Location = Point(12, 148);
        bt_filter_Sepia_Thread->Size = System::Drawing::Size(184, 30);
        bt_filter_Sepia_Thread->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_filter_Sepia_Thread_Click);
        this->Controls->Add(bt_filter_Sepia_Thread);

        bt_single = gcnew Button();
        bt_single->Name = "bt_single";
        bt_single->Text = "Filtro CPU";
        bt_single->Location = Point(202, 148);
        bt_single->Size = System::Drawing::Size(184, 30);
        bt_single->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_single_Click);
        this->Controls->Add(bt_single);

        bt_multi = gcnew Button();
        bt_multi->Name = "bt_multi";
        bt_multi->Text = "Filtro MultiThread";
        bt_multi->Location = Point(392, 148);
        bt_multi->Size = System::Drawing::Size(184, 30);
        bt_multi->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_multi_Click);
        this->Controls->Add(bt_multi);

        bt_gpu = gcnew Button();
        bt_gpu->Name = "bt_gpu";
        bt_gpu->Text = "Filtro CUDA";
        bt_gpu->Location = Point(582, 148);
        bt_gpu->Size = System::Drawing::Size(184, 30);
        bt_gpu->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_gpu_Click);
        this->Controls->Add(bt_gpu);

        bt_pipeline = gcnew Button();
        bt_pipeline->Name = "bt_pipeline";
        bt_pipeline->Text = "Pipeline 3 filtros";
        bt_pipeline->Location = Point(12, 182);
        bt_pipeline->Size = System::Drawing::Size(184, 30);
        bt_pipeline->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_pipeline_Click);
        this->Controls->Add(bt_pipeline);

        bt_export = gcnew Button();
        bt_export->Name = "bt_export";
        bt_export->Text = "Exportar CSV";
        bt_export->Location = Point(202, 182);
        bt_export->Size = System::Drawing::Size(184, 30);
        bt_export->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_export_Click);
        this->Controls->Add(bt_export);

        bt_close_copy = gcnew Button();
        bt_close_copy->Name = "bt_close_copy";
        bt_close_copy->Text = "Limpar CPU";
        bt_close_copy->Location = Point(392, 182);
        bt_close_copy->Size = System::Drawing::Size(184, 30);
        bt_close_copy->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_close_copy_Click);
        this->Controls->Add(bt_close_copy);

        bt_close_output = gcnew Button();
        bt_close_output->Name = "bt_close_output";
        bt_close_output->Text = "Limpar GPU";
        bt_close_output->Location = Point(582, 182);
        bt_close_output->Size = System::Drawing::Size(184, 30);
        bt_close_output->Click += gcnew EventHandler(this, &Pavic_gui_2024_Form::bt_close_output_Click);
        this->Controls->Add(bt_close_output);

        Label^ filterLabel = gcnew Label();
        filterLabel->Text = "Filtro para comparar:";
        filterLabel->Location = Point(790, 12);
        filterLabel->AutoSize = true;
        Controls->Add(filterLabel);
        comboFilter = gcnew ComboBox();
        comboFilter->DropDownStyle = ComboBoxStyle::DropDownList;
        comboFilter->Items->Add("Sepia");
        comboFilter->Items->Add("Negativo");
        comboFilter->Items->Add("Escala de cinza");
        comboFilter->Items->Add("Blur 3x3");
        comboFilter->SelectedIndex = 0;
        comboFilter->Location = Point(790, 34);
        comboFilter->Width = 185;
        Controls->Add(comboFilter);

        Label^ threadLabel = gcnew Label();
        threadLabel->Text = "Threads CPU:";
        threadLabel->Location = Point(790, 65);
        threadLabel->AutoSize = true;
        Controls->Add(threadLabel);
        threads = gcnew NumericUpDown();
        threads->Minimum = Decimal(1);
        threads->Maximum = Decimal(128);
        threads->Value = Decimal(Math::Max(1, Math::Min(128, Environment::ProcessorCount)));
        threads->Location = Point(900, 63);
        threads->Width = 75;
        Controls->Add(threads);

        Label^ repeatLabel = gcnew Label();
        repeatLabel->Text = "Repeticoes:";
        repeatLabel->Location = Point(790, 95);
        repeatLabel->AutoSize = true;
        Controls->Add(repeatLabel);
        repetitions = gcnew NumericUpDown();
        repetitions->Minimum = Decimal(1);
        repetitions->Maximum = Decimal(30);
        repetitions->Value = Decimal(5);
        repetitions->Location = Point(900, 93);
        repetitions->Width = 75;
        Controls->Add(repetitions);

        lb_timer = gcnew Label();
        lb_timer->Location = Point(12, 224);
        lb_timer->Size = System::Drawing::Size(1176, 30);
        lb_timer->Text = "Abra uma imagem para iniciar.";
        Controls->Add(lb_timer);

        lb_original = gcnew Label();
        lb_original->Text = "Original";
        lb_original->Location = Point(12, 255);
        lb_original->Size = System::Drawing::Size(286, 44);
        Controls->Add(lb_original);
        pbox_input = gcnew PictureBox();
        pbox_input->Name = "pbox_input";
        pbox_input->Location = Point(12, 300);
        pbox_input->Size = System::Drawing::Size(286, 320);
        pbox_input->BorderStyle = BorderStyle::FixedSingle;
        pbox_input->SizeMode = PictureBoxSizeMode::Zoom;
        Controls->Add(pbox_input);

        lb_single = gcnew Label();
        lb_single->Text = "CPU Single-thread";
        lb_single->Location = Point(308, 255);
        lb_single->Size = System::Drawing::Size(286, 44);
        Controls->Add(lb_single);
        pbox_copy = gcnew PictureBox();
        pbox_copy->Name = "pbox_copy";
        pbox_copy->Location = Point(308, 300);
        pbox_copy->Size = System::Drawing::Size(286, 320);
        pbox_copy->BorderStyle = BorderStyle::FixedSingle;
        pbox_copy->SizeMode = PictureBoxSizeMode::Zoom;
        Controls->Add(pbox_copy);

        lb_multi = gcnew Label();
        lb_multi->Text = "CPU Multi-thread";
        lb_multi->Location = Point(604, 255);
        lb_multi->Size = System::Drawing::Size(286, 44);
        Controls->Add(lb_multi);
        pbox_multi = gcnew PictureBox();
        pbox_multi->Name = "pbox_multi";
        pbox_multi->Location = Point(604, 300);
        pbox_multi->Size = System::Drawing::Size(286, 320);
        pbox_multi->BorderStyle = BorderStyle::FixedSingle;
        pbox_multi->SizeMode = PictureBoxSizeMode::Zoom;
        Controls->Add(pbox_multi);

        lb_gpu = gcnew Label();
        lb_gpu->Text = "GPU CUDA";
        lb_gpu->Location = Point(900, 255);
        lb_gpu->Size = System::Drawing::Size(286, 44);
        Controls->Add(lb_gpu);
        pbox_output = gcnew PictureBox();
        pbox_output->Name = "pbox_output";
        pbox_output->Location = Point(900, 300);
        pbox_output->Size = System::Drawing::Size(286, 320);
        pbox_output->BorderStyle = BorderStyle::FixedSingle;
        pbox_output->SizeMode = PictureBoxSizeMode::Zoom;
        Controls->Add(pbox_output);

        textB_Time = gcnew TextBox();
        textB_Time->Multiline = true;
        textB_Time->ReadOnly = true;
        textB_Time->ScrollBars = ScrollBars::Vertical;
        textB_Time->Location = Point(12, 635);
        textB_Time->Size = System::Drawing::Size(1176, 90);
        Controls->Add(textB_Time);
        this->ResumeLayout(false);
    }

    // Libera a imagem antiga para evitar acumulo de memoria GDI+.
    void ReplaceImage(PictureBox^ box, Image^ image)
    {
        Image^ old = box->Image;
        box->Image = image;
        if (old != nullptr) delete old;
    }

    void ClearImages()
    {
        ReplaceImage(pbox_input, nullptr);
        ReplaceImage(pbox_copy, nullptr);
        ReplaceImage(pbox_multi, nullptr);
        ReplaceImage(pbox_output, nullptr);
        if (original != nullptr) { delete original; original = nullptr; }
    }

    void bt_open_Click(Object^ sender, EventArgs^ e)
    {
        OpenFileDialog^ dialog = gcnew OpenFileDialog();
        dialog->Filter = "Imagens|*.png;*.jpg;*.jpeg;*.bmp;*.tif;*.tiff;*.gif|Todos os arquivos|*.*";
        try
        {
            try
            {
                if (dialog->ShowDialog() != System::Windows::Forms::DialogResult::OK) return;
                Image^ loaded = Image::FromFile(dialog->FileName);
                Bitmap^ normalized = nullptr;
                try { normalized = ImageProcessorWrapper::Normalize(loaded); }
                finally { delete loaded; }
                ClearImages();
                original = normalized;
                ReplaceImage(pbox_input, gcnew Bitmap(original));
                lb_original->Text = String::Format("Original: {0} x {1}", original->Width, original->Height);
                lb_single->Text = "CPU Single-thread";
                lb_multi->Text = "CPU Multi-thread";
                lb_gpu->Text = "GPU CUDA";
                textB_Time->Clear();
                lb_timer->Text = "Imagem carregada.";
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Erro ao abrir"); }
        }
        finally { delete dialog; }
    }

    void bt_copy_Click(Object^ sender, EventArgs^ e)
    {
        if (original != nullptr) ReplaceImage(pbox_copy, gcnew Bitmap(original));
    }
    void bt_close_Click(Object^ sender, EventArgs^ e) { ClearImages(); }
    void bt_close_copy_Click(Object^ sender, EventArgs^ e)
    {
        ReplaceImage(pbox_copy, nullptr);
        ReplaceImage(pbox_multi, nullptr);
        lb_single->Text = "CPU Single-thread";
        lb_multi->Text = "CPU Multi-thread";
    }
    void bt_close_output_Click(Object^ sender, EventArgs^ e)
    {
        ReplaceImage(pbox_output, nullptr);
        lb_gpu->Text = "GPU CUDA";
    }
    void bt_exit_Click(Object^ sender, EventArgs^ e) { this->Close(); }

    String^ FilterName(int filter)
    {
        if (filter == 0) return "Sepia";
        if (filter == 1) return "Negativo";
        if (filter == 2) return "Cinza";
        return "Blur";
    }
    String^ ModeName(int mode)
    {
        if (mode == 0) return "CPU single";
        if (mode == 1) return "CPU multi";
        return "CUDA";
    }

    // Mede o mesmo filtro sobre a mesma entrada, sem incluir abertura/desenho da imagem.
    array<Byte>^ Benchmark(array<Byte>^ input, int filter, int mode, bool pipeline,
                           double% meanMs, double% meanKernel)
    {
        int count = Decimal::ToInt32(repetitions->Value);
        int workers = Decimal::ToInt32(threads->Value);
        double totalMs = 0;
        double totalKernel = 0;
        array<Byte>^ output = nullptr;
        if (mode == 2) ImageProcessorWrapper::PrepareCuda();
        // Uma execucao de aquecimento, seguida por count medicoes.
        for (int r = -1; r < count; ++r)
        {
            double elapsed = 0;
            float kernel = 0;
            if (!pipeline)
            {
                output = ImageProcessorWrapper::Apply(input, original->Width, original->Height,
                                                      filter, mode, workers, elapsed, kernel);
            }
            else
            {
                // Pipeline: cinza -> negativo -> blur, mesma ordem em todos os modos.
                double t1, t2, t3;
                float k1, k2, k3;
                array<Byte>^ a = ImageProcessorWrapper::Apply(input, original->Width, original->Height, 2, mode, workers, t1, k1);
                array<Byte>^ b = ImageProcessorWrapper::Apply(a, original->Width, original->Height, 1, mode, workers, t2, k2);
                output = ImageProcessorWrapper::Apply(b, original->Width, original->Height, 3, mode, workers, t3, k3);
                elapsed = t1 + t2 + t3;
                kernel = k1 + k2 + k3;
            }
            if (r >= 0) { totalMs += elapsed; totalKernel += kernel; }
        }
        meanMs = totalMs / count;
        meanKernel = totalKernel / count;
        String^ name = FilterName(filter);

        if (pipeline) name = "Pipeline";

        String^ gpuTime = "";

        if (mode == 2) gpuTime = String::Format(CultureInfo::InvariantCulture, "{0:F6}", meanKernel);

        int usedThreads = mode == 0 ? 1 : (mode == 1 ? Math::Min(workers, original->Height) : 0);
        csv->AppendLine(String::Format(CultureInfo::InvariantCulture,
            "{0};{1};{2};{3};{4};{5};{6:F6};{7}",
            gcnew array<Object^>{name, ModeName(mode), original->Width, original->Height, usedThreads, count, meanMs, gpuTime}));
        return output;
    }

    void DisplayResult(array<Byte>^ bytes, int mode, double elapsed, double kernel)
    {
        Bitmap^ bitmap = ImageProcessorWrapper::ToBitmap(bytes, original->Width, original->Height);
        if (mode == 0)
        {
            ReplaceImage(pbox_copy, bitmap);
            lb_single->Text = String::Format("CPU Single-thread: {0:F3} ms", elapsed);
        }
        else if (mode == 1)
        {
            ReplaceImage(pbox_multi, bitmap);
            lb_multi->Text = String::Format("CPU Multi-thread: {0:F3} ms", elapsed);
        }
        else
        {
            ReplaceImage(pbox_output, bitmap);
            lb_gpu->Text = String::Format("CUDA total: {0:F3} ms | Kernel: {1:F3} ms", elapsed, kernel);
        }
    }

    bool EqualPixels(array<Byte>^ a, array<Byte>^ b)
    {
        if (a == nullptr || b == nullptr || a->Length != b->Length) return false;
        for (int i = 0; i < a->Length; ++i)
            if (a[i] != b[i]) return false;
        return true;
    }

    void RunOne(int filter, int mode)
    {
        if (original == nullptr) { MessageBox::Show("Abra uma imagem primeiro."); return; }
        try
        {
            try
            {
                UseWaitCursor = true;
                array<Byte>^ input = ImageProcessorWrapper::ReadPixels(original);
                double elapsed, kernel;
                array<Byte>^ result = Benchmark(input, filter, mode, false, elapsed, kernel);
                DisplayResult(result, mode, elapsed, kernel);
                lb_timer->Text = FilterName(filter) + " - " + ModeName(mode);
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Falha no processamento"); }
        }
        finally { UseWaitCursor = false; }
    }

    void RunComparison(bool pipeline)
    {
        if (original == nullptr) { MessageBox::Show("Abra uma imagem primeiro."); return; }
        try
        {
            try
            {
                UseWaitCursor = true;
                int filter = comboFilter->SelectedIndex;
                array<Byte>^ input = ImageProcessorWrapper::ReadPixels(original);
                double single, multi, gpu, kernel, unused;
                array<Byte>^ a = Benchmark(input, filter, 0, pipeline, single, unused);
                DisplayResult(a, 0, single, unused);
                array<Byte>^ b = Benchmark(input, filter, 1, pipeline, multi, unused);
                DisplayResult(b, 1, multi, unused);
                String^ multiSpeed = "N/A";
                if (multi > 0) multiSpeed = String::Format("{0:F2}", single / multi);
                textB_Time->Text = String::Format("CPU: speedup {0}x; pixels iguais: {1}", multiSpeed, EqualPixels(a,b));
                // Se a GPU falhar, resultados CPU continuam disponiveis.
                try
                {
                    array<Byte>^ c = Benchmark(input, filter, 2, pipeline, gpu, kernel);
                    DisplayResult(c, 2, gpu, kernel);
                    String^ gpuSpeed = "N/A";
                    if (gpu > 0) gpuSpeed = String::Format("{0:F2}", single / gpu);
                    textB_Time->AppendText(String::Format("\r\nCUDA: speedup {0}x; pixels iguais: {1}", gpuSpeed, EqualPixels(a,c)));
                }
                catch (Exception^ ex)
                {
                    ReplaceImage(pbox_output, nullptr);
                    lb_gpu->Text = "CUDA indisponivel";
                    textB_Time->AppendText("\r\nCUDA: " + ex->Message);
                }
                lb_timer->Text = FilterName(filter);
                if (pipeline) lb_timer->Text = "Pipeline: cinza -> negativo -> blur";
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Erro"); }
        }
        finally { UseWaitCursor = false; }
    }

    // Filtros regionais do projeto-base: mantem o restante da imagem intacto.
    void ApplySepiaRegion(int region)
    {
        if (original == nullptr) { MessageBox::Show("Abra uma imagem primeiro."); return; }
        try
        {
            array<Byte>^ input = ImageProcessorWrapper::ReadPixels(original);
            array<Byte>^ output = safe_cast<array<Byte>^>(input->Clone());
            int w = original->Width, h = original->Height;
            System::Diagnostics::Stopwatch^ timer = System::Diagnostics::Stopwatch::StartNew();
            for (int y = 0; y < h; ++y)
            {
                for (int x = 0; x < w; ++x)
                {
                    bool selected = (region == 0 && y < h/2) || (region == 1 && y >= h/2) ||
                                    (region == 2 && x < w/2) || (region == 3 && x >= w/2);
                    if (!selected) continue;
                    int i = (y*w+x)*4;
                    int b = input[i], g = input[i+1], r = input[i+2];
                    output[i] = (Byte)Math::Min(255, (272*r+534*g+131*b)/1000);
                    output[i+1] = (Byte)Math::Min(255, (349*r+686*g+168*b)/1000);
                    output[i+2] = (Byte)Math::Min(255, (393*r+769*g+189*b)/1000);
                }
            }
            timer->Stop();
            DisplayResult(output, 0, timer->Elapsed.TotalMilliseconds, 0);
            lb_timer->Text = "Sepia regional (uma execucao; fora do benchmark)";
        }
        catch (Exception^ ex) { MessageBox::Show(ex->Message, "Erro"); }
    }

    void bt_filter_bw_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(2, 0);
    }

    void bt_filter_Sepia_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(0, 0);
    }

    void bt_filter_Sepia_MultiThread_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(0, 1);
    }

    void bt_filter_Sepia_Thread_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(0, 1);
    }

    void btCuda_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(0, 2);
    }

    void bt_negative_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(1, 0);
    }

    void bt_negative_multi_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(1, 1);
    }

    void bt_negative_cuda_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(1, 2);
    }

    void bt_compare_Click(Object^ sender, EventArgs^ e)
    {
        RunComparison(false);
    }

    void bt_pipeline_Click(Object^ sender, EventArgs^ e)
    {
        RunComparison(true);
    }

    void bt_filter_Sepia_top_Click(Object^ sender, EventArgs^ e)
    {
        ApplySepiaRegion(0);
    }

    void bt_filter_Sepia_botton_Click(Object^ sender, EventArgs^ e)
    {
        ApplySepiaRegion(1);
    }

    void bt_filter_Sepia_left_Click(Object^ sender, EventArgs^ e)
    {
        ApplySepiaRegion(2);
    }

    void button1_Click(Object^ sender, EventArgs^ e)
    {
        ApplySepiaRegion(3);
    }

    void bt_single_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(comboFilter->SelectedIndex, 0);
    }

    void bt_multi_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(comboFilter->SelectedIndex, 1);
    }

    void bt_gpu_Click(Object^ sender, EventArgs^ e)
    {
        RunOne(comboFilter->SelectedIndex, 2);
    }

    void bt_export_Click(Object^ sender, EventArgs^ e)
    {
        SaveFileDialog^ dialog = gcnew SaveFileDialog();
        dialog->Filter = "CSV|*.csv";
        dialog->FileName = "resultados.csv";
        try
        {
            try
            {
                if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
                    File::WriteAllText(dialog->FileName, csv->ToString());
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Erro ao salvar"); }
        }
        finally { delete dialog; }
    }
};
}
