#include "MainForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
void Main(cli::array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // MAKE SURE 'GymManagerUI2025' MATCHES YOUR PROJECT NAME
    GymManagerUI2025::MainForm form;
    Application::Run(% form);
}