#include "loginAdmin.h"
#include "AdminDashboard.h"
#include <msclr/marshal_cppstd.h>
#include <sqltypes.h>
using namespace System;
using namespace System::Windows::Forms;
SQLINTEGER adminId = 0;
SQLINTEGER trainNum = 0;



[STAThread]
void main(array<System::String^>^ args)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew AlgoTrainguiAdmin::loginAdmin());
}