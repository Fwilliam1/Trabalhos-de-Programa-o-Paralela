// Entrada da aplicacao C++/CLI. Nenhuma chamada CUDA nesta etapa.
#include "Pavic_gui_2024_Form.h"
using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main()
{
    Console::WriteLine("PAVIC: iniciando Windows Forms...");
    try
    {
        Application::EnableVisualStyles();
        Application::SetCompatibleTextRenderingDefault(false);
        pavicgui2024::Pavic_gui_2024_Form^ form = gcnew pavicgui2024::Pavic_gui_2024_Form();
        Console::WriteLine("Formulario criado. Iniciando loop de eventos.");
        Application::Run(form);
        return 0;
    }
    catch (Exception^ ex)
    {
        Console::WriteLine(ex->ToString());
        MessageBox::Show(ex->ToString(), "Erro de inicializacao");
        return 1;
    }
}
