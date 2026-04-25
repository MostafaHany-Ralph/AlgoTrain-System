#pragma once
#include <windows.h>
#include <sqlext.h>
#include <sqltypes.h>
#include <sql.h>
#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <iomanip>
#include <limits>
#include <windows.h>
#include <sqlext.h>
#include <sqltypes.h>
#include <sql.h>
#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <stdexcept>
#include <cwchar>

#include <algorithm>
#include <iostream>
#include <map>
#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>
#include <stdexcept> // For runtime_error
#include <climits>   // For INT_MAX
#include <algorithm> // For std::reverse
#include <utility>   // For std::pair
#include <cwchar>    // For wide character handling
#include <unordered_map>
#include <vector>
#include <stdexcept> // For runtime_error
#include <climits>   // For INT_MAX
#include <algorithm> // For std::reverse
#include <utility>   // For std::pair
#include <cwchar>    // For wide character handling
#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>
#include <stdexcept> // For runtime_error
#include <climits>   // For INT_MAX
#include <algorithm> // For std::reverse
#include <utility>   // For std::pair
#include <stdexcept>
#include <iostream>
#include <map>
#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>
#include <stdexcept> // For runtime_error
#include <climits>   // For INT_MAX
#include <algorithm> // For std::reverse
#include <utility>   // For std::pair
#include <string>    // For std::wstring
#include <locale>    // For locale settings
#include <unordered_map>
#include <vector>
#include <stdexcept> // For runtime_error
#include <climits>   // For INT_MAX
#include <algorithm> // For std::reverse
#include <utility>
#include <msclr/marshal.h>
#include <msclr/marshal_cppstd.h>
#include <msclr/marshal_cppstd.h>
namespace AlgoHelpCustomer {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for signup
	/// </summary>
	public ref class signup : public System::Windows::Forms::Form
	{
	public:
		signup(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~signup()
		{
			if (components)
			{
				delete components;
			}
		}

	protected:












	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Button^ login_btn;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ textBox1;




	private: System::Windows::Forms::Panel^ pass_tb;
	private: System::Windows::Forms::Panel^ pn_home;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::TextBox^ textBox4;

	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::TextBox^ textBox3;

	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::TextBox^ textBox2;



	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(signup::typeid));
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->login_btn = (gcnew System::Windows::Forms::Button());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->pass_tb = (gcnew System::Windows::Forms::Panel());
			this->pn_home = (gcnew System::Windows::Forms::Panel());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->textBox2 = (gcnew System::Windows::Forms::TextBox());
			this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->textBox4 = (gcnew System::Windows::Forms::TextBox());
			this->pass_tb->SuspendLayout();
			this->pn_home->SuspendLayout();
			this->SuspendLayout();
			// 
			// label2
			// 
			this->label2->Anchor = System::Windows::Forms::AnchorStyles::Left;
			this->label2->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 19.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->ForeColor = System::Drawing::Color::Transparent;
			this->label2->Location = System::Drawing::Point(74, 170);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(220, 44);
			this->label2->TabIndex = 6;
			this->label2->Text = L"Name";
			this->label2->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->label2->Click += gcnew System::EventHandler(this, &signup::label2_Click);
			// 
			// login_btn
			// 
			this->login_btn->Anchor = System::Windows::Forms::AnchorStyles::Bottom;
			this->login_btn->BackColor = System::Drawing::Color::Transparent;
			this->login_btn->Cursor = System::Windows::Forms::Cursors::Hand;
			this->login_btn->Location = System::Drawing::Point(330, 579);
			this->login_btn->Name = L"login_btn";
			this->login_btn->Size = System::Drawing::Size(127, 39);
			this->login_btn->TabIndex = 5;
			this->login_btn->Text = L"Signup";
			this->login_btn->UseVisualStyleBackColor = false;
			this->login_btn->Click += gcnew System::EventHandler(this, &signup::login_btn_Click);
			// 
			// label1
			// 
			this->label1->Anchor = System::Windows::Forms::AnchorStyles::Top;
			this->label1->BackColor = System::Drawing::Color::Transparent;
			this->label1->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 19.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->ForeColor = System::Drawing::Color::Transparent;
			this->label1->Location = System::Drawing::Point(14, 25);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(772, 44);
			this->label1->TabIndex = 4;
			this->label1->Text = L"Signup";
			this->label1->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// textBox1
			// 
			this->textBox1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->textBox1->BackColor = System::Drawing::SystemColors::HighlightText;
			this->textBox1->ForeColor = System::Drawing::SystemColors::InactiveCaptionText;
			this->textBox1->Location = System::Drawing::Point(370, 182);
			this->textBox1->Margin = System::Windows::Forms::Padding(3, 10, 3, 10);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(346, 31);
			this->textBox1->TabIndex = 2;
			// 
			// pass_tb
			// 
			this->pass_tb->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->pass_tb->BackColor = System::Drawing::Color::Transparent;
			this->pass_tb->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pass_tb->Controls->Add(this->label5);
			this->pass_tb->Controls->Add(this->textBox4);
			this->pass_tb->Controls->Add(this->label4);
			this->pass_tb->Controls->Add(this->textBox3);
			this->pass_tb->Controls->Add(this->label3);
			this->pass_tb->Controls->Add(this->textBox2);
			this->pass_tb->Controls->Add(this->label2);
			this->pass_tb->Controls->Add(this->login_btn);
			this->pass_tb->Controls->Add(this->label1);
			this->pass_tb->Controls->Add(this->textBox1);
			this->pass_tb->Location = System::Drawing::Point(338, 37);
			this->pass_tb->Name = L"pass_tb";
			this->pass_tb->Size = System::Drawing::Size(804, 671);
			this->pass_tb->TabIndex = 0;
			// 
			// pn_home
			// 
			this->pn_home->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pn_home.BackgroundImage")));
			this->pn_home->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
			this->pn_home->Controls->Add(this->pass_tb);
			this->pn_home->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pn_home->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 12));
			this->pn_home->Location = System::Drawing::Point(0, 0);
			this->pn_home->Name = L"pn_home";
			this->pn_home->Size = System::Drawing::Size(1482, 820);
			this->pn_home->TabIndex = 5;
			// 
			// label3
			// 
			this->label3->Anchor = System::Windows::Forms::AnchorStyles::Left;
			this->label3->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 19.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->ForeColor = System::Drawing::Color::Transparent;
			this->label3->Location = System::Drawing::Point(74, 256);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(220, 44);
			this->label3->TabIndex = 8;
			this->label3->Text = L"Email";
			this->label3->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// textBox2
			// 
			this->textBox2->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->textBox2->BackColor = System::Drawing::SystemColors::HighlightText;
			this->textBox2->ForeColor = System::Drawing::SystemColors::InactiveCaptionText;
			this->textBox2->Location = System::Drawing::Point(370, 268);
			this->textBox2->Margin = System::Windows::Forms::Padding(3, 10, 3, 10);
			this->textBox2->Name = L"textBox2";
			this->textBox2->Size = System::Drawing::Size(346, 31);
			this->textBox2->TabIndex = 7;
			// 
			// textBox3
			// 
			this->textBox3->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->textBox3->BackColor = System::Drawing::SystemColors::HighlightText;
			this->textBox3->ForeColor = System::Drawing::SystemColors::InactiveCaptionText;
			this->textBox3->Location = System::Drawing::Point(370, 348);
			this->textBox3->Margin = System::Windows::Forms::Padding(3, 10, 3, 10);
			this->textBox3->Name = L"textBox3";
			this->textBox3->Size = System::Drawing::Size(346, 31);
			this->textBox3->TabIndex = 9;
			// 
			// label4
			// 
			this->label4->Anchor = System::Windows::Forms::AnchorStyles::Left;
			this->label4->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 19.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label4->ForeColor = System::Drawing::Color::Transparent;
			this->label4->Location = System::Drawing::Point(74, 336);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(220, 44);
			this->label4->TabIndex = 10;
			this->label4->Text = L"Phone";
			this->label4->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// label5
			// 
			this->label5->Anchor = System::Windows::Forms::AnchorStyles::Left;
			this->label5->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 19.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label5->ForeColor = System::Drawing::Color::Transparent;
			this->label5->Location = System::Drawing::Point(74, 423);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(220, 44);
			this->label5->TabIndex = 12;
			this->label5->Text = L"Password";
			this->label5->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// textBox4
			// 
			this->textBox4->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->textBox4->BackColor = System::Drawing::SystemColors::HighlightText;
			this->textBox4->ForeColor = System::Drawing::SystemColors::InactiveCaptionText;
			this->textBox4->Location = System::Drawing::Point(370, 435);
			this->textBox4->Margin = System::Windows::Forms::Padding(3, 10, 3, 10);
			this->textBox4->Name = L"textBox4";
			this->textBox4->PasswordChar = '*';
			this->textBox4->Size = System::Drawing::Size(346, 31);
			this->textBox4->TabIndex = 11;
			// 
			// signup
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1482, 820);
			this->Controls->Add(this->pn_home);
			this->Name = L"signup";
			this->Text = L"signup";
			this->Load += gcnew System::EventHandler(this, &signup::signup_Load);
			this->pass_tb->ResumeLayout(false);
			this->pass_tb->PerformLayout();
			this->pn_home->ResumeLayout(false);
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void signup_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void label3_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void textBox3_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void email_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label2_Click(System::Object^ sender, System::EventArgs^ e) {
}



	   SQLHDBC connectToDatabase() {
		   SQLHENV env;
		   SQLHDBC dbc;
		   SQLRETURN ret;

		   SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
		   SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
		   SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);

		   SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
		   ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_COMPLETE);

		   if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
			   show_error(dbc, SQL_HANDLE_DBC);
			   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
			   SQLFreeHandle(SQL_HANDLE_ENV, env);
			   return NULL;
		   }
		   return dbc;
	   }





	   void show_error(SQLHANDLE handle, SQLSMALLINT type) {
		   SQLWCHAR sql_state[6], message[SQL_MAX_MESSAGE_LENGTH];
		   SQLINTEGER native_error;
		   SQLSMALLINT message_length;

		   if (SQLGetDiagRec(type, handle, 1, sql_state, &native_error, message, SQL_MAX_MESSAGE_LENGTH, &message_length) == SQL_SUCCESS) {
			   std::wstring errorMsg = L"SQL Error: " + std::wstring(message) + L"\nSQL State: " + std::wstring(sql_state);
			   MessageBox::Show(gcnew System::String(errorMsg.c_str()), "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		   }
	   }

	   std::wstring encryptPassword(const std::wstring& password, char key) {
		   std::wstring encrypted = password;
		   for (auto& ch : encrypted) {
			   ch ^= key;
		   }
		   return encrypted;
	   }

private: System::Void login_btn_Click(System::Object^ sender, System::EventArgs^ e) {
	// Convert managed strings to std::wstring
	msclr::interop::marshal_context context;
	std::wstring username = context.marshal_as<std::wstring>(textBox1->Text);   // Username
	std::wstring email = context.marshal_as<std::wstring>(textBox2->Text);      // Email
	std::wstring phone = context.marshal_as<std::wstring>(textBox3->Text);      // Phone
	std::wstring password = context.marshal_as<std::wstring>(textBox4->Text);   // Password

	// Validate inputs
	if (username.empty() || password.empty() || email.empty() || phone.empty()) {
		MessageBox::Show("Please fill in all fields", "Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}

	// Email must contain @
	if (email.find(L'@') == std::wstring::npos) {
		MessageBox::Show("Invalid email! Please enter a valid email address.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}

	// Validate phone
	for (wchar_t c : phone) {
		if (!iswdigit(c)) {
			MessageBox::Show("Invalid phone number! Please enter only numbers.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
	}

	// Connect to database
	SQLHDBC dbc = connectToDatabase();
	if (!dbc) {
		MessageBox::Show("Failed to connect to database", "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}

	// Encrypt password
	std::wstring encryptedPassword = encryptPassword(password, 'K');

	// Insert into Customers table
	SQLHSTMT stmt;
	SQLRETURN ret;
	SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);

	std::wstring query = L"INSERT INTO Customers (Username, Password, Email, Phone) VALUES (?, ?, ?, ?)";
	ret = SQLPrepare(stmt, (SQLWCHAR*)query.c_str(), SQL_NTS);
	if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
		show_error(stmt, SQL_HANDLE_STMT);
		SQLFreeHandle(SQL_HANDLE_STMT, stmt);
		SQLDisconnect(dbc);
		return;
	}

	// Bind parameters
	SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 100, 0, (SQLWCHAR*)username.c_str(), 0, NULL);
	SQLBindParameter(stmt, 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 100, 0, (SQLWCHAR*)encryptedPassword.c_str(), 0, NULL);
	SQLBindParameter(stmt, 3, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 100, 0, (SQLWCHAR*)email.c_str(), 0, NULL);
	SQLBindParameter(stmt, 4, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 20, 0, (SQLWCHAR*)phone.c_str(), 0, NULL);

	// Execute
	ret = SQLExecute(stmt);
	if (SQL_SUCCEEDED(ret)) {
		MessageBox::Show("Customer signup successful!", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}
	else {
		MessageBox::Show("Customer signup failed!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		show_error(stmt, SQL_HANDLE_STMT);
	}

	// Cleanup
	SQLFreeHandle(SQL_HANDLE_STMT, stmt);
	SQLDisconnect(dbc);
}

};
}
