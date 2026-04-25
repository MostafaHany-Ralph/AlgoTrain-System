#include "visitedPlaner.h"

using namespace System;
using namespace System::Windows::Forms;
[STAThread]
void main(array<System::String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew todotest::todo());
    
    
    
    
}