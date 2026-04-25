#include "customerDashboard.h"
#include "signup.h"
#include "login.h"
#include <msclr/marshal_cppstd.h>


using namespace System;
using namespace System::Windows::Forms;

SQLINTEGER idd = 0;
[STAThread]
void main(array<String^>^args) {

	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew AlgoHelpCustomer::login);



}


