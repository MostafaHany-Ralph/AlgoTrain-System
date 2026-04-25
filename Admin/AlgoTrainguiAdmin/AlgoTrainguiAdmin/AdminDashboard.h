#pragma once
#include "ExpirationInputDialog.h" // For expiration time input dialog   
#include <msclr/marshal_cppstd.h>
#include <mutex>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <thread>
#include <windows.h>
#include <sqlext.h>
#include <sqltypes.h>
#include <sql.h>
#include <vcclr.h>
#include<string>
#include <string>
#include <iostream>
#include <sql.h>
#include <sqlext.h>
#include <stdexcept>
#include <msclr/marshal_cppstd.h> // For string conversions   conn
#include <sql.h>
#include <sqlext.h>
#include <mutex>
#include <vector>
#include <string>
#include <iostream>
#include <codecvt>


struct ProblemData {
    int problemID;
    int priority;
    std::wstring problemType;
    std::wstring description;
    int carNum;
    bool carNumIsNull;
    std::wstring trainNum;
};

struct ProblemNode {
    ProblemData data;
    ProblemNode* next;

    ProblemNode(const ProblemData& d) : data(d), next(nullptr) {}
};

class LinkedListPriorityQueue {
private:
    ProblemNode* head = nullptr;

public:
    ~LinkedListPriorityQueue() {
        while (!empty()) {
            pop();
        }
    }

    void push(const ProblemData& problem) {
        ProblemNode* newNode = new ProblemNode(problem);

        // Case 1: List is empty or new node has higher priority than head
        if (head == nullptr || problem.priority > head->data.priority) {
            newNode->next = head;
            head = newNode;
        }
        else {
            // Case 2: Insert in the correct position maintaining FIFO for equal priorities
            ProblemNode* current = head;
            // Traverse until we find the node *before* the insertion point
            while (current->next != nullptr && current->next->data.priority >= problem.priority) {
                current = current->next;
            }
            // Insert newNode after current (maintains FIFO for equal priorities)       msclr
            newNode->next = current->next;
            current->next = newNode;
        }
    }

    ProblemData pop() {
        if (empty()) {
            throw std::runtime_error("Priority queue is empty");
        }
        ProblemNode* temp = head;
        ProblemData poppedData = temp->data;
        head = head->next;
        delete temp;
        return poppedData;
    }

    ProblemData top() const {
        if (empty()) {
            throw std::runtime_error("Priority queue is empty");
        }
        return head->data;
    }

    bool empty() const {
        return head == nullptr;
    }

    void displayAndClear(System::Windows::Forms::DataGridView^ dataGridView) {
        // Clear existing rows and columns
        dataGridView->Rows->Clear();
        dataGridView->Columns->Clear();

        if (empty()) {
            // Add a single column to display the message
            dataGridView->Columns->Add("Message", "Message");
            dataGridView->Rows->Add("No pending problems found.");
            return;
        }

        // Define columns for the DataGridView
        dataGridView->Columns->Add("ProblemID", "Problem ID");
        dataGridView->Columns->Add("Priority", "Priority");
        dataGridView->Columns->Add("TrainNum", "Train Num");
        dataGridView->Columns->Add("ProblemType", "Type");
        dataGridView->Columns->Add("CarNum", "Car Number");
        dataGridView->Columns->Add("Description", "Description");

        // Populate rows with problem data
        int count = 1;
        while (!empty()) {
            ProblemData problem = pop();
            dataGridView->Rows->Add(
                problem.problemID,
                problem.priority,
                gcnew System::String(problem.trainNum.c_str()),
                gcnew System::String(problem.problemType.c_str()),
                problem.carNumIsNull ? "N/A" : System::Convert::ToString(problem.carNum),
                problem.description.empty() ? "N/A" : gcnew System::String(problem.description.c_str())
            );
        }

        // Adjust column widths to fit content
        dataGridView->AutoResizeColumns();
    }
};





















extern SQLINTEGER adminId;
extern SQLINTEGER trainNum;

namespace AlgoTrainguiAdmin {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Threading;
    using namespace System::Runtime::InteropServices;  // For Marshal   RunBackgroundThread
    using namespace System::Windows::Forms; // For ListBox
    using namespace System::Drawing;
    using namespace System::Diagnostics;

    void show_error(SQLHANDLE handle, SQLSMALLINT type);
    void printSQLError(SQLHDBC dbc);
    std::string wstringToString(const std::wstring& wstr);
    std::string getTrainNumByAdminID(SQLHDBC dbc, int adminID);
    void printQRCodesByTrainNum(SQLHDBC dbc, const std::string& trainNum, System::Windows::Forms::ListBox^ qrListBox);
    void deleteExpiredIDs(SQLHDBC dbc, bool* running);
    void backgroundDeleteExpiredIDs(SQLHDBC dbc, bool* running);
    void generateAndInsertQRCode(SQLHDBC dbc, const std::string& adminTrainNum, int year, int month, int day, int hour, int minute, int second, System::Windows::Forms::ListBox^ qrListBox);
    extern std::recursive_mutex dbMutex;
    inline static std::wstring string_to_wstring(const std::string& str) {
        try {
            std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
            return converter.from_bytes(str);
        }
        catch (const std::range_error& e) {
            throw std::runtime_error("Conversion error: Invalid character sequence in string");
        }
        catch (const std::exception& e) {
            throw std::runtime_error("Conversion error: " + std::string(e.what()));
        }
    }


    // Provided OrderInfo struct
   

    void finalizeTrainBookings(SQLHDBC dbc, const std::wstring& trainNumW);
    // Provided finalizeTrainBookings function
   






    public ref class AdminDashboard : public System::Windows::Forms::Form
    {
    private:
        SQLHDBC dbc;
        bool running;
        Thread^ backgroundThread;

        // Member variables for dialog input
        System::String^ notificationPriority;
        System::String^ notificationMessage;
        System::Windows::Forms::DialogResult dialogResult;
        System::Windows::Forms::ComboBox^ priorityComboBox;
        System::Windows::Forms::TextBox^ messageTextBox;
    private: System::Windows::Forms::TextBox^ textBox1;
    private: System::Windows::Forms::Button^ button5;
    private: System::Windows::Forms::Button^ button10;
    private: System::Windows::Forms::Button^ snd_ntf_btn;
    private: System::Windows::Forms::Button^ button11;
    private: System::Windows::Forms::ListBox^ listBox1_for_orders;

    private: System::Windows::Forms::DataGridView^ dataGridView1;
    private: System::Windows::Forms::Button^ button13;
    private: System::Windows::Forms::DataGridView^ dataGridView2;




           System::Windows::Forms::Form^ dialog;

           // Event handlers for dialog buttons
           System::Void okButton_Click(System::Object^ sender, System::EventArgs^ e) {
               if (priorityComboBox->SelectedIndex == -1) {
                   MessageBox::Show("Please select a priority.", "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }
               if (System::String::IsNullOrWhiteSpace(messageTextBox->Text)) {
                   MessageBox::Show("Message cannot be empty.", "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }
               notificationPriority = priorityComboBox->SelectedItem->ToString();
               notificationMessage = messageTextBox->Text;
               dialogResult = System::Windows::Forms::DialogResult::OK;
               dialog->Close();
           }

           System::Void cancelButton_Click(System::Object^ sender, System::EventArgs^ e) {
               dialogResult = System::Windows::Forms::DialogResult::Cancel;
               dialog->Close();
           }

           SQLHDBC nativeConnect(SQLHENV& env)
           {
               SQLHDBC dbc = NULL;

               SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
               SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
               SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);

               SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
               SQLWCHAR outConnStr[1024];
               SQLSMALLINT outConnStrLen;
               SQLRETURN ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, outConnStr, sizeof(outConnStr) / sizeof(SQLWCHAR), &outConnStrLen, SQL_DRIVER_COMPLETE);

               if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
                   show_error(dbc, SQL_HANDLE_DBC);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   return NULL;
               }

               return dbc;
           }

    public:
        AdminDashboard(void)
        {
            InitializeComponent();
            running = true;

            SQLHENV env;
            dbc = nativeConnect(env);

            if (dbc != NULL) {
                backgroundThread = gcnew Thread(gcnew ThreadStart(this, &AdminDashboard::RunBackgroundThread));
                backgroundThread->Start();
            }
        }

    protected:
        ~AdminDashboard()
        {
            if (components)
            {
                delete components;
            }

            running = false;

            if (backgroundThread != nullptr && backgroundThread->IsAlive) {
                backgroundThread->Join();
            }

            if (dbc != NULL) {
                SQLDisconnect(dbc);
                SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                dbc = NULL;
            }
        }

    private:
        void RunBackgroundThread() {
            bool localRunning = running;
            bool* runningPtr = &localRunning;
            pin_ptr<SQLHDBC> pinnedDbc = &dbc;
            backgroundDeleteExpiredIDs(*pinnedDbc, runningPtr);
            running = localRunning;
        }

    private:
        System::Windows::Forms::Panel^ notifications;
        System::Windows::Forms::Label^ label6;
        System::Windows::Forms::Panel^ home;
        System::Windows::Forms::Panel^ panel1;
        System::Windows::Forms::Label^ label7;
        System::Windows::Forms::Panel^ pn_navbar;
        System::Windows::Forms::Button^ button8;
        System::Windows::Forms::Button^ button7;
        System::Windows::Forms::Button^ button6;


        System::Windows::Forms::Button^ button3;
        System::Windows::Forms::Button^ button2;

        System::Windows::Forms::Panel^ orders;
        System::Windows::Forms::Label^ label4;
        System::Windows::Forms::Panel^ favourites;
        System::Windows::Forms::Panel^ complaints;
        System::Windows::Forms::Label^ label1;
        System::Windows::Forms::Panel^ trains;
        System::Windows::Forms::Panel^ pn_homepage;
        System::Windows::Forms::Panel^ scan_id;
        System::Windows::Forms::Label^ label5;
        System::Windows::Forms::Button^ button12;
        System::Windows::Forms::Button^ button9;
        //System::Windows::Forms::Button^ snd_ntf_btn;
        System::Windows::Forms::ListBox^ qrListBox;
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(AdminDashboard::typeid));
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle1 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle2 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle3 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            this->notifications = (gcnew System::Windows::Forms::Panel());
            this->snd_ntf_btn = (gcnew System::Windows::Forms::Button());
            this->label6 = (gcnew System::Windows::Forms::Label());
            this->home = (gcnew System::Windows::Forms::Panel());
            this->panel1 = (gcnew System::Windows::Forms::Panel());
            this->label7 = (gcnew System::Windows::Forms::Label());
            this->pn_navbar = (gcnew System::Windows::Forms::Panel());
            this->button8 = (gcnew System::Windows::Forms::Button());
            this->button7 = (gcnew System::Windows::Forms::Button());
            this->button6 = (gcnew System::Windows::Forms::Button());
            this->button5 = (gcnew System::Windows::Forms::Button());
            this->button3 = (gcnew System::Windows::Forms::Button());
            this->button2 = (gcnew System::Windows::Forms::Button());
            this->orders = (gcnew System::Windows::Forms::Panel());
            this->dataGridView2 = (gcnew System::Windows::Forms::DataGridView());
            this->button13 = (gcnew System::Windows::Forms::Button());
            this->listBox1_for_orders = (gcnew System::Windows::Forms::ListBox());
            this->button11 = (gcnew System::Windows::Forms::Button());
            this->label4 = (gcnew System::Windows::Forms::Label());
            this->favourites = (gcnew System::Windows::Forms::Panel());
            this->label5 = (gcnew System::Windows::Forms::Label());
            this->complaints = (gcnew System::Windows::Forms::Panel());
            this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
            this->label1 = (gcnew System::Windows::Forms::Label());
            this->trains = (gcnew System::Windows::Forms::Panel());
            this->button12 = (gcnew System::Windows::Forms::Button());
            this->pn_homepage = (gcnew System::Windows::Forms::Panel());
            this->scan_id = (gcnew System::Windows::Forms::Panel());
            this->qrListBox = (gcnew System::Windows::Forms::ListBox());
            this->button9 = (gcnew System::Windows::Forms::Button());
            this->notifications->SuspendLayout();
            this->home->SuspendLayout();
            this->pn_navbar->SuspendLayout();
            this->orders->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView2))->BeginInit();
            this->favourites->SuspendLayout();
            this->complaints->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
            this->trains->SuspendLayout();
            this->pn_homepage->SuspendLayout();
            this->scan_id->SuspendLayout();
            this->SuspendLayout();
            // 
            // notifications
            // 
            this->notifications->BackColor = System::Drawing::Color::Black;
            this->notifications->Controls->Add(this->snd_ntf_btn);
            this->notifications->Controls->Add(this->label6);
            this->notifications->Dock = System::Windows::Forms::DockStyle::Fill;
            this->notifications->Location = System::Drawing::Point(0, 0);
            this->notifications->Name = L"notifications";
            this->notifications->Size = System::Drawing::Size(1519, 779);
            this->notifications->TabIndex = 4;
            // 
            // snd_ntf_btn
            // 
            this->snd_ntf_btn->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->snd_ntf_btn->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->snd_ntf_btn->Cursor = System::Windows::Forms::Cursors::Hand;
            this->snd_ntf_btn->FlatAppearance->BorderSize = 0;
            this->snd_ntf_btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->snd_ntf_btn->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->snd_ntf_btn->ForeColor = System::Drawing::SystemColors::MenuHighlight;
            this->snd_ntf_btn->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->snd_ntf_btn->Location = System::Drawing::Point(757, 312);
            this->snd_ntf_btn->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->snd_ntf_btn->Name = L"snd_ntf_btn";
            this->snd_ntf_btn->Size = System::Drawing::Size(274, 65);
            this->snd_ntf_btn->TabIndex = 8;
            this->snd_ntf_btn->Text = L"Send Notifications";
            this->snd_ntf_btn->UseVisualStyleBackColor = false;
            this->snd_ntf_btn->Click += gcnew System::EventHandler(this, &AdminDashboard::snd_ntf_btn_Click);
            // 
            // label6
            // 
            this->label6->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 24));
            this->label6->ForeColor = System::Drawing::SystemColors::ButtonFace;
            this->label6->Location = System::Drawing::Point(275, 0);
            this->label6->Name = L"label6";
            this->label6->Size = System::Drawing::Size(1244, 174);
            this->label6->TabIndex = 1;
            this->label6->Text = L"Notifications";
            this->label6->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // home
            // 
            this->home->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->home->Controls->Add(this->panel1);
            this->home->Controls->Add(this->label7);
            this->home->Dock = System::Windows::Forms::DockStyle::Fill;
            this->home->Location = System::Drawing::Point(0, 0);
            this->home->Name = L"home";
            this->home->Size = System::Drawing::Size(1519, 779);
            this->home->TabIndex = 9;
            // 
            // panel1
            // 
            this->panel1->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"panel1.BackgroundImage")));
            this->panel1->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Zoom;
            this->panel1->Location = System::Drawing::Point(283, 12);
            this->panel1->Name = L"panel1";
            this->panel1->Size = System::Drawing::Size(1233, 316);
            this->panel1->TabIndex = 1;
            // 
            // label7
            // 
            this->label7->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->label7->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->label7->Location = System::Drawing::Point(277, 428);
            this->label7->Name = L"label7";
            this->label7->Size = System::Drawing::Size(1242, 63);
            this->label7->TabIndex = 0;
            this->label7->Text = L"Welcome to AlgoTrain Admin Panel – Manage, Monitor, and Enhance the Railway Exper"
                L"ience!";
            this->label7->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // pn_navbar
            // 
            this->pn_navbar->BackColor = System::Drawing::Color::Black;
            this->pn_navbar->Controls->Add(this->button8);
            this->pn_navbar->Controls->Add(this->button7);
            this->pn_navbar->Controls->Add(this->button6);
            this->pn_navbar->Controls->Add(this->button5);
            this->pn_navbar->Controls->Add(this->button3);
            this->pn_navbar->Controls->Add(this->button2);
            this->pn_navbar->Dock = System::Windows::Forms::DockStyle::Left;
            this->pn_navbar->Location = System::Drawing::Point(0, 0);
            this->pn_navbar->Name = L"pn_navbar";
            this->pn_navbar->Size = System::Drawing::Size(277, 779);
            this->pn_navbar->TabIndex = 4;
            // 
            // button8
            // 
            this->button8->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button8->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button8->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button8->FlatAppearance->BorderSize = 0;
            this->button8->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button8->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button8->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button8->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button8.Image")));
            this->button8->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button8->Location = System::Drawing::Point(21, 135);
            this->button8->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button8->Name = L"button8";
            this->button8->Size = System::Drawing::Size(184, 65);
            this->button8->TabIndex = 7;
            this->button8->Text = L"Home";
            this->button8->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
            this->button8->UseVisualStyleBackColor = false;
            this->button8->Click += gcnew System::EventHandler(this, &AdminDashboard::button8_Click);
            // 
            // button7
            // 
            this->button7->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button7->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button7->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button7->FlatAppearance->BorderSize = 0;
            this->button7->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button7->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button7->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button7->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button7.Image")));
            this->button7->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button7->Location = System::Drawing::Point(21, 627);
            this->button7->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button7->Name = L"button7";
            this->button7->Size = System::Drawing::Size(253, 65);
            this->button7->TabIndex = 6;
            this->button7->Text = L"LogOut";
            this->button7->UseVisualStyleBackColor = false;
            this->button7->Click += gcnew System::EventHandler(this, &AdminDashboard::button7_Click);
            // 
            // button6
            // 
            this->button6->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button6->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button6->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button6->FlatAppearance->BorderSize = 0;
            this->button6->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button6->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button6->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button6->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button6.Image")));
            this->button6->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button6->Location = System::Drawing::Point(21, 489);
            this->button6->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button6->Name = L"button6";
            this->button6->Size = System::Drawing::Size(226, 65);
            this->button6->TabIndex = 5;
            this->button6->Text = L"complaint ";
            this->button6->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
            this->button6->UseVisualStyleBackColor = false;
            this->button6->Click += gcnew System::EventHandler(this, &AdminDashboard::button6_Click);
            // 
            // button5
            // 
            this->button5->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button5->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button5->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button5->FlatAppearance->BorderSize = 0;
            this->button5->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button5->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button5->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button5->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button5.Image")));
            this->button5->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button5->Location = System::Drawing::Point(22, 396);
            this->button5->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button5->Name = L"button5";
            this->button5->Size = System::Drawing::Size(249, 65);
            this->button5->TabIndex = 4;
            this->button5->Text = L"Notifications";
            this->button5->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
            this->button5->UseVisualStyleBackColor = false;
            this->button5->Click += gcnew System::EventHandler(this, &AdminDashboard::button5_Click);
            // 
            // button3
            // 
            this->button3->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button3->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button3->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button3->FlatAppearance->BorderSize = 0;
            this->button3->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button3->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button3->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button3->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button3.Image")));
            this->button3->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button3->Location = System::Drawing::Point(18, 312);
            this->button3->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button3->Name = L"button3";
            this->button3->Size = System::Drawing::Size(184, 65);
            this->button3->TabIndex = 2;
            this->button3->Text = L"Orders";
            this->button3->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
            this->button3->UseVisualStyleBackColor = false;
            this->button3->Click += gcnew System::EventHandler(this, &AdminDashboard::button3_Click);
            // 
            // button2
            // 
            this->button2->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button2->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button2->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button2->FlatAppearance->BorderSize = 0;
            this->button2->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button2->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button2->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button2.Image")));
            this->button2->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button2->Location = System::Drawing::Point(15, 228);
            this->button2->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button2->Name = L"button2";
            this->button2->Size = System::Drawing::Size(259, 65);
            this->button2->TabIndex = 1;
            this->button2->Text = L"Generate Id";
            this->button2->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
            this->button2->UseVisualStyleBackColor = false;
            this->button2->Click += gcnew System::EventHandler(this, &AdminDashboard::button2_Click);
            // 
            // orders
            // 
            this->orders->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->orders->Controls->Add(this->dataGridView2);
            this->orders->Controls->Add(this->button13);
            this->orders->Controls->Add(this->listBox1_for_orders);
            this->orders->Controls->Add(this->button11);
            this->orders->Controls->Add(this->label4);
            this->orders->Dock = System::Windows::Forms::DockStyle::Fill;
            this->orders->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->orders->Location = System::Drawing::Point(0, 0);
            this->orders->Name = L"orders";
            this->orders->Size = System::Drawing::Size(1519, 779);
            this->orders->TabIndex = 6;
            // 
            // dataGridView2
            // 
            this->dataGridView2->AllowUserToAddRows = false;
            this->dataGridView2->AllowUserToDeleteRows = false;
            this->dataGridView2->BackgroundColor = System::Drawing::SystemColors::ActiveCaptionText;
            dataGridViewCellStyle1->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle1->BackColor = System::Drawing::Color::White;
            dataGridViewCellStyle1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 7.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            dataGridViewCellStyle1->ForeColor = System::Drawing::Color::Black;
            dataGridViewCellStyle1->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle1->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle1->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
            this->dataGridView2->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
            this->dataGridView2->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            dataGridViewCellStyle2->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle2->BackColor = System::Drawing::Color::Black;
            dataGridViewCellStyle2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 7.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            dataGridViewCellStyle2->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            dataGridViewCellStyle2->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle2->SelectionForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle2->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
            this->dataGridView2->DefaultCellStyle = dataGridViewCellStyle2;
            this->dataGridView2->GridColor = System::Drawing::Color::White;
            this->dataGridView2->Location = System::Drawing::Point(557, 334);
            this->dataGridView2->Name = L"dataGridView2";
            this->dataGridView2->ReadOnly = true;
            this->dataGridView2->RowHeadersWidth = 51;
            this->dataGridView2->RowTemplate->Height = 24;
            this->dataGridView2->Size = System::Drawing::Size(825, 332);
            this->dataGridView2->TabIndex = 11;
            // 
            // button13
            // 
            this->button13->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button13->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button13->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button13->FlatAppearance->BorderSize = 0;
            this->button13->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button13->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button13->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button13->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button13.Image")));
            this->button13->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button13->Location = System::Drawing::Point(1152, 175);
            this->button13->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button13->Name = L"button13";
            this->button13->Size = System::Drawing::Size(297, 65);
            this->button13->TabIndex = 10;
            this->button13->Text = L"Manage Oeders";
            this->button13->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
            this->button13->UseVisualStyleBackColor = false;
            this->button13->Click += gcnew System::EventHandler(this, &AdminDashboard::button13_Click);
            // 
            // listBox1_for_orders
            // 
            this->listBox1_for_orders->BackColor = System::Drawing::SystemColors::InactiveCaptionText;
            this->listBox1_for_orders->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->listBox1_for_orders->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.2F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->listBox1_for_orders->ForeColor = System::Drawing::SystemColors::InactiveBorder;
            this->listBox1_for_orders->FormattingEnabled = true;
            this->listBox1_for_orders->ItemHeight = 31;
            this->listBox1_for_orders->Location = System::Drawing::Point(509, 284);
            this->listBox1_for_orders->Name = L"listBox1_for_orders";
            this->listBox1_for_orders->Size = System::Drawing::Size(802, 341);
            this->listBox1_for_orders->TabIndex = 9;
            // 
            // button11
            // 
            this->button11->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button11->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button11->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button11->FlatAppearance->BorderSize = 0;
            this->button11->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button11->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button11->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button11->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button11.Image")));
            this->button11->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button11->Location = System::Drawing::Point(388, 175);
            this->button11->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button11->Name = L"button11";
            this->button11->Size = System::Drawing::Size(297, 65);
            this->button11->TabIndex = 8;
            this->button11->Text = L"Finalize Oeders";
            this->button11->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
            this->button11->UseVisualStyleBackColor = false;
            this->button11->Click += gcnew System::EventHandler(this, &AdminDashboard::button11_Click);
            // 
            // label4
            // 
            this->label4->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 24));
            this->label4->Location = System::Drawing::Point(283, 0);
            this->label4->Name = L"label4";
            this->label4->Size = System::Drawing::Size(1236, 150);
            this->label4->TabIndex = 0;
            this->label4->Text = L"Orders";
            this->label4->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // favourites
            // 
            this->favourites->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->favourites->Controls->Add(this->label5);
            this->favourites->Dock = System::Windows::Forms::DockStyle::Fill;
            this->favourites->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->favourites->Location = System::Drawing::Point(0, 0);
            this->favourites->Name = L"favourites";
            this->favourites->Size = System::Drawing::Size(1519, 779);
            this->favourites->TabIndex = 5;
            // 
            // label5
            // 
            this->label5->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 24, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label5->Location = System::Drawing::Point(280, 0);
            this->label5->Name = L"label5";
            this->label5->Size = System::Drawing::Size(1236, 150);
            this->label5->TabIndex = 1;
            this->label5->Text = L"Your Favourite Trains";
            this->label5->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // complaints
            // 
            this->complaints->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->complaints->Controls->Add(this->dataGridView1);
            this->complaints->Controls->Add(this->label1);
            this->complaints->Dock = System::Windows::Forms::DockStyle::Fill;
            this->complaints->Location = System::Drawing::Point(0, 0);
            this->complaints->Name = L"complaints";
            this->complaints->Size = System::Drawing::Size(1519, 779);
            this->complaints->TabIndex = 8;
            // 
            // dataGridView1
            // 
            this->dataGridView1->AllowUserToAddRows = false;
            this->dataGridView1->AllowUserToDeleteRows = false;
            this->dataGridView1->BackgroundColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->dataGridView1->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dataGridView1->GridColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->dataGridView1->Location = System::Drawing::Point(504, 175);
            this->dataGridView1->Name = L"dataGridView1";
            this->dataGridView1->ReadOnly = true;
            this->dataGridView1->RowHeadersWidth = 51;
            dataGridViewCellStyle3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->dataGridView1->RowsDefaultCellStyle = dataGridViewCellStyle3;
            this->dataGridView1->RowTemplate->Height = 24;
            this->dataGridView1->Size = System::Drawing::Size(1003, 448);
            this->dataGridView1->TabIndex = 2;
            // 
            // label1
            // 
            this->label1->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 24));
            this->label1->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->label1->Location = System::Drawing::Point(276, 0);
            this->label1->Name = L"label1";
            this->label1->Size = System::Drawing::Size(1243, 159);
            this->label1->TabIndex = 0;
            this->label1->Text = L"Problrms";
            this->label1->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // trains
            // 
            this->trains->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->trains->Controls->Add(this->button12);
            this->trains->Dock = System::Windows::Forms::DockStyle::Fill;
            this->trains->Location = System::Drawing::Point(0, 0);
            this->trains->Name = L"trains";
            this->trains->Size = System::Drawing::Size(1519, 779);
            this->trains->TabIndex = 7;
            // 
            // button12
            // 
            this->button12->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button12->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button12->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button12->FlatAppearance->BorderSize = 0;
            this->button12->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button12->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->button12->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button12->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button12->Location = System::Drawing::Point(789, 74);
            this->button12->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button12->Name = L"button12";
            this->button12->Size = System::Drawing::Size(242, 65);
            this->button12->TabIndex = 8;
            this->button12->Text = L"Trains";
            this->button12->UseVisualStyleBackColor = false;
            // 
            // pn_homepage
            // 
            this->pn_homepage->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->pn_homepage->Controls->Add(this->complaints);
            this->pn_homepage->Controls->Add(this->trains);
            this->pn_homepage->Controls->Add(this->scan_id);
            this->pn_homepage->Controls->Add(this->orders);
            this->pn_homepage->Controls->Add(this->favourites);
            this->pn_homepage->Controls->Add(this->home);
            this->pn_homepage->Controls->Add(this->notifications);
            this->pn_homepage->Dock = System::Windows::Forms::DockStyle::Fill;
            this->pn_homepage->Location = System::Drawing::Point(0, 0);
            this->pn_homepage->Name = L"pn_homepage";
            this->pn_homepage->Size = System::Drawing::Size(1519, 779);
            this->pn_homepage->TabIndex = 5;
            // 
            // scan_id
            // 
            this->scan_id->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->scan_id->Controls->Add(this->qrListBox);
            this->scan_id->Controls->Add(this->button9);
            this->scan_id->Dock = System::Windows::Forms::DockStyle::Fill;
            this->scan_id->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->scan_id->Location = System::Drawing::Point(0, 0);
            this->scan_id->Name = L"scan_id";
            this->scan_id->Size = System::Drawing::Size(1519, 779);
            this->scan_id->TabIndex = 3;
            // 
            // qrListBox
            // 
            this->qrListBox->BackColor = System::Drawing::SystemColors::InactiveCaptionText;
            this->qrListBox->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->qrListBox->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->qrListBox->ForeColor = System::Drawing::SystemColors::InactiveBorder;
            this->qrListBox->FormattingEnabled = true;
            this->qrListBox->ItemHeight = 20;
            this->qrListBox->Location = System::Drawing::Point(628, 253);
            this->qrListBox->Name = L"qrListBox";
            this->qrListBox->Size = System::Drawing::Size(491, 360);
            this->qrListBox->TabIndex = 9;
            this->qrListBox->SelectedIndexChanged += gcnew System::EventHandler(this, &AdminDashboard::qrListBox_SelectedIndexChanged);
            // 
            // button9
            // 
            this->button9->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button9->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button9->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button9->FlatAppearance->BorderSize = 0;
            this->button9->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button9->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F));
            this->button9->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button9->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button9->Location = System::Drawing::Point(731, 147);
            this->button9->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button9->Name = L"button9";
            this->button9->Size = System::Drawing::Size(300, 65);
            this->button9->TabIndex = 8;
            this->button9->Text = L"Generate Id";
            this->button9->UseVisualStyleBackColor = false;
            this->button9->Click += gcnew System::EventHandler(this, &AdminDashboard::button9_Click);
            // 
            // AdminDashboard
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(1519, 779);
            this->Controls->Add(this->pn_navbar);
            this->Controls->Add(this->pn_homepage);
            this->Name = L"AdminDashboard";
            this->Text = L"AdminDashboard";
            this->Load += gcnew System::EventHandler(this, &AdminDashboard::AdminDashboard_Load);
            this->notifications->ResumeLayout(false);
            this->home->ResumeLayout(false);
            this->pn_navbar->ResumeLayout(false);
            this->orders->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView2))->EndInit();
            this->favourites->ResumeLayout(false);
            this->complaints->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
            this->trains->ResumeLayout(false);
            this->pn_homepage->ResumeLayout(false);
            this->scan_id->ResumeLayout(false);
            this->ResumeLayout(false);

        }
#pragma endregion

    private:
        System::Void button8_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(home);
            home->BringToFront();
            home->Show();
            pn_homepage->Show();
            pn_navbar->Show();
        }

        System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(trains);
            trains->BringToFront();
            trains->Show();
            pn_homepage->Show();
            pn_navbar->Show();
        }

        System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(orders);
            orders->BringToFront();
            orders->Show();
            pn_homepage->Show();
            pn_navbar->Show();
        }

        System::Void button4_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(favourites);
            favourites->BringToFront();
            favourites->Show();
            pn_homepage->Show();
            pn_navbar->Show();
        }

        System::Void button5_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(notifications);
            notifications->BringToFront();
            notifications->Show();
            pn_homepage->Show();
            pn_navbar->Show();
        }


        void fetchAndDisplayAdminProblems(SQLHDBC dbc, System::Windows::Forms::DataGridView^ dataGridView) {
            SQLHSTMT stmtAdmin = SQL_NULL_HSTMT;
            SQLHSTMT stmtProblems = SQL_NULL_HSTMT;
            SQLRETURN ret;

            SQLWCHAR adminTrainNumW[101] = { 0 }; // Buffer for admin's train number
            SQLLEN trainNumLen = SQL_NULL_DATA;

            // --- Step 0: Validate logged-in admin ---
            if (adminId <= 0) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error: No valid admin logged in. Cannot fetch problems.");
                return;
            }

            // --- Step 1: Get the TrainNum for the logged-in admin ---
            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmtAdmin);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error allocating statement handle (Admin Check).");
                show_error(dbc, SQL_HANDLE_DBC);
                return;
            }

            SQLWCHAR queryAdmin[] = L"SELECT TrainNum FROM Admins WHERE AdminID = ?";
            ret = SQLPrepare(stmtAdmin, queryAdmin, SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error preparing query (Admin Check).");
                show_error(stmtAdmin, SQL_HANDLE_STMT);
                SQLFreeHandle(SQL_HANDLE_STMT, stmtAdmin);
                return;
            }

            ret = SQLBindParameter(stmtAdmin, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &adminId, 0, NULL);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error binding parameter (Admin Check).");
                show_error(stmtAdmin, SQL_HANDLE_STMT);
                SQLFreeHandle(SQL_HANDLE_STMT, stmtAdmin);
                return;
            }

            ret = SQLExecute(stmtAdmin);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error executing admin check query.");
                show_error(stmtAdmin, SQL_HANDLE_STMT);
                SQLFreeHandle(SQL_HANDLE_STMT, stmtAdmin);
                return;
            }

            // Bind the result column for TrainNum
            ret = SQLBindCol(stmtAdmin, 1, SQL_C_WCHAR, adminTrainNumW, sizeof(adminTrainNumW), &trainNumLen);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error binding column (Admin Check - TrainNum).");
                show_error(stmtAdmin, SQL_HANDLE_STMT);
                SQLFreeHandle(SQL_HANDLE_STMT, stmtAdmin);
                return;
            }

            // Fetch the result
            ret = SQLFetch(stmtAdmin);
            if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
                if (trainNumLen == SQL_NULL_DATA || trainNumLen <= 0 || adminTrainNumW[0] == L'\0') {
                    dataGridView->Columns->Add("Error", "Error");
                    dataGridView->Rows->Add(System::String::Format(L"Admin (ID: {0}) is not assigned to a specific train. Cannot fetch problems.", adminId));
                    SQLFreeHandle(SQL_HANDLE_STMT, stmtAdmin);
                    return;
                }
                // Ensure null termination
                if (trainNumLen > 0 && trainNumLen < sizeof(adminTrainNumW) - sizeof(SQLWCHAR)) {
                    adminTrainNumW[trainNumLen / sizeof(SQLWCHAR)] = L'\0';
                }
                else if (trainNumLen >= sizeof(adminTrainNumW) - sizeof(SQLWCHAR)) {
                    adminTrainNumW[100] = L'\0';
                }
                dataGridView->Columns->Add("Message", "Message");
                dataGridView->Rows->Add(System::String::Format(L"Fetching problems for Train: {0}", gcnew System::String(adminTrainNumW)));
            }
            else if (ret == SQL_NO_DATA) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(System::String::Format(L"Error: Admin record not found (ID: {0}). Cannot fetch problems.", adminId));
                SQLFreeHandle(SQL_HANDLE_STMT, stmtAdmin);
                return;
            }
            else {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error fetching admin data.");
                show_error(stmtAdmin, SQL_HANDLE_STMT);
                SQLFreeHandle(SQL_HANDLE_STMT, stmtAdmin);
                return;
            }

            SQLFreeHandle(SQL_HANDLE_STMT, stmtAdmin);

            // --- Step 2: Fetch problems for the admin's TrainNum ---
            LinkedListPriorityQueue problemQueue;

            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmtProblems);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error allocating statement handle (Problems Fetch).");
                show_error(dbc, SQL_HANDLE_DBC);
                return;
            }

            SQLWCHAR queryProblems[] = L"SELECT ProblemID, Priority, ProblemType, Description, CarNum, TrainNum FROM Problems WHERE TrainNum = ?";
            ret = SQLPrepare(stmtProblems, queryProblems, SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error preparing query (Problems Fetch).");
                show_error(stmtProblems, SQL_HANDLE_STMT);
                SQLFreeHandle(SQL_HANDLE_STMT, stmtProblems);
                return;
            }

            ret = SQLBindParameter(stmtProblems, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 100, 0, adminTrainNumW, 0, &trainNumLen);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error binding parameter (Problems Fetch - TrainNum).");
                show_error(stmtProblems, SQL_HANDLE_STMT);
                SQLFreeHandle(SQL_HANDLE_STMT, stmtProblems);
                return;
            }

            ret = SQLExecute(stmtProblems);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error executing problems fetch query.");
                show_error(stmtProblems, SQL_HANDLE_STMT);
                SQLFreeHandle(SQL_HANDLE_STMT, stmtProblems);
                return;
            }

            // --- Step 3: Fetch results and push into Priority Queue ---
            ProblemData currentProblem;
            SQLWCHAR problemTypeBuf[101];
            SQLWCHAR descriptionBuf[501];
            SQLWCHAR fetchedTrainNumBuf[101];
            SQLLEN indicator_ProblemID, indicator_Priority, indicator_ProblemType;
            SQLLEN indicator_Description, indicator_CarNum, indicator_TrainNum;

            while (SQL_SUCCEEDED(SQLFetch(stmtProblems))) {
                currentProblem.carNumIsNull = false;
                indicator_Description = 0;
                indicator_CarNum = 0;

                ret = SQLGetData(stmtProblems, 1, SQL_C_SLONG, &currentProblem.problemID, sizeof(currentProblem.problemID), &indicator_ProblemID);
                if (!SQL_SUCCEEDED(ret)) {
                    dataGridView->Columns->Add("Error", "Error");
                    dataGridView->Rows->Add(L"Error getting ProblemID");
                    continue;
                }

                ret = SQLGetData(stmtProblems, 2, SQL_C_SLONG, &currentProblem.priority, sizeof(currentProblem.priority), &indicator_Priority);
                if (!SQL_SUCCEEDED(ret)) {
                    dataGridView->Columns->Add("Error", "Error");
                    dataGridView->Rows->Add(L"Error getting Priority");
                    continue;
                }

                ret = SQLGetData(stmtProblems, 3, SQL_C_WCHAR, problemTypeBuf, sizeof(problemTypeBuf), &indicator_ProblemType);
                if (SQL_SUCCEEDED(ret) && indicator_ProblemType != SQL_NULL_DATA) {
                    problemTypeBuf[indicator_ProblemType / sizeof(SQLWCHAR)] = L'\0';
                    currentProblem.problemType = problemTypeBuf;
                }
                else {
                    currentProblem.problemType = L"Unknown";
                }

                descriptionBuf[0] = L'\0';
                ret = SQLGetData(stmtProblems, 4, SQL_C_WCHAR, descriptionBuf, sizeof(descriptionBuf), &indicator_Description);
                if (SQL_SUCCEEDED(ret) && indicator_Description != SQL_NULL_DATA) {
                    size_t len = indicator_Description / sizeof(SQLWCHAR);
                    if (len >= (sizeof(descriptionBuf) / sizeof(SQLWCHAR))) {
                        len = (sizeof(descriptionBuf) / sizeof(SQLWCHAR)) - 1;
                    }
                    descriptionBuf[len] = L'\0';
                    currentProblem.description = descriptionBuf;
                }
                else {
                    currentProblem.description.clear();
                }

                ret = SQLGetData(stmtProblems, 5, SQL_C_SLONG, &currentProblem.carNum, sizeof(currentProblem.carNum), &indicator_CarNum);
                if (!SQL_SUCCEEDED(ret) || indicator_CarNum == SQL_NULL_DATA) {
                    currentProblem.carNumIsNull = true;
                    currentProblem.carNum = -1;
                }
                else {
                    currentProblem.carNumIsNull = false;
                }

                ret = SQLGetData(stmtProblems, 6, SQL_C_WCHAR, fetchedTrainNumBuf, sizeof(fetchedTrainNumBuf), &indicator_TrainNum);
                if (SQL_SUCCEEDED(ret) && indicator_TrainNum != SQL_NULL_DATA) {
                    fetchedTrainNumBuf[indicator_TrainNum / sizeof(SQLWCHAR)] = L'\0';
                    currentProblem.trainNum = fetchedTrainNumBuf;
                }
                else {
                    currentProblem.trainNum = L"Unknown";
                }

                problemQueue.push(currentProblem);
            }

            if (ret != SQL_NO_DATA && !SQL_SUCCEEDED(ret)) {
                dataGridView->Columns->Add("Error", "Error");
                dataGridView->Rows->Add(L"Error occurred during fetching problems.");
                show_error(stmtProblems, SQL_HANDLE_STMT);
            }

            SQLFreeHandle(SQL_HANDLE_STMT, stmtProblems);

            // --- Step 4: Display Problems in the DataGridView ---
            problemQueue.displayAndClear(dataGridView);
        }

       
        System::Void button6_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(complaints);
            complaints->BringToFront();
            complaints->Show();
            pn_homepage->Show();
            pn_navbar->Show();

            SQLHENV env = SQL_NULL_HSTMT;
            SQLHDBC dbc = SQL_NULL_HDBC;
            SQLRETURN ret;

            // Allocate environment handle
            ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView1->Columns->Add("Error", "Error");
                dataGridView1->Rows->Add(L"Error allocating environment handle.");
                return;
            }

            // Set ODBC version to 3
            ret = SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView1->Columns->Add("Error", "Error");
                dataGridView1->Rows->Add(L"Error setting ODBC version.");
                SQLFreeHandle(SQL_HANDLE_ENV, env);
                return;
            }

            // Allocate connection handle
            ret = SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView1->Columns->Add("Error", "Error");
                dataGridView1->Rows->Add(L"Error allocating connection handle.");
                SQLFreeHandle(SQL_HANDLE_ENV, env);
                return;
            }

            // DSN-less connection string
            SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";

            // Connect to the database
            ret = SQLDriverConnect(dbc, nullptr, connStr, SQL_NTS, nullptr, 0, nullptr, SQL_DRIVER_NOPROMPT);
            if (!SQL_SUCCEEDED(ret)) {
                dataGridView1->Columns->Add("Error", "Error");
                dataGridView1->Rows->Add(L"Error connecting to database.");
                show_error(dbc, SQL_HANDLE_DBC);
                SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                SQLFreeHandle(SQL_HANDLE_ENV, env);
                return;
            }

            // Fetch and display problems
            fetchAndDisplayAdminProblems(dbc, dataGridView1);

            // Clean up
            SQLDisconnect(dbc);
            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
            SQLFreeHandle(SQL_HANDLE_ENV, env);
        }

        


       

        System::Void button7_Click(System::Object^ sender, System::EventArgs^ e) {
            Application::Exit();
            System::Windows::Forms::Application::Restart();
        }

        System::Void show_btn_Click(System::Object^ sender, System::EventArgs^ e) {
        }

        System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(scan_id);
            scan_id->BringToFront();
            scan_id->Show();
            pn_homepage->Show();
            pn_navbar->Show();
        }


        System::Void button9_Click(System::Object^ sender, System::EventArgs^ e) {
            if (dbc == NULL) {
                MessageBox::Show("Database connection failed.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            pin_ptr<SQLHDBC> pinnedDbc = &dbc;
            std::string trainNumStr = getTrainNumByAdminID(*pinnedDbc, adminId);
            if (trainNumStr.empty()) {
                MessageBox::Show("Failed to retrieve TrainNum for AdminID.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            ExpirationInputDialog^ dialog = gcnew ExpirationInputDialog();
            if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                int year = dialog->Year;
                int month = dialog->Month;
                int day = dialog->Day;
                int hour = dialog->Hour;
                int minute = dialog->Minute;
                int second = dialog->Second;

                generateAndInsertQRCode(*pinnedDbc, trainNumStr, year, month, day, hour, minute, second, qrListBox);
            }
        }

        System::Void qrListBox_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
        }




    private: System::Void snd_ntf_btn_Click(System::Object^ sender, System::EventArgs^ e) {
        // Initialize dialog result
        dialogResult = System::Windows::Forms::DialogResult::Cancel;
        notificationPriority = nullptr;
        notificationMessage = nullptr;

        // Create a dialog form dynamically
        dialog = gcnew System::Windows::Forms::Form();
        dialog->Text = L"Add Notification";
        dialog->Size = System::Drawing::Size(280, 200);
        dialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        dialog->MaximizeBox = false;
        dialog->MinimizeBox = false;
        dialog->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;

        // Priority Label
        System::Windows::Forms::Label^ priorityLabel = gcnew System::Windows::Forms::Label();
        priorityLabel->Text = L"Priority:";
        priorityLabel->Location = System::Drawing::Point(20, 20);
        priorityLabel->Size = System::Drawing::Size(50, 20);
        dialog->Controls->Add(priorityLabel);

        // Priority ComboBox
        priorityComboBox = gcnew System::Windows::Forms::ComboBox();
        priorityComboBox->Location = System::Drawing::Point(80, 17);
        priorityComboBox->Size = System::Drawing::Size(150, 21);
        priorityComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
        priorityComboBox->Items->AddRange(gcnew array<System::String^> { "High", "Normal", "Low" });
        priorityComboBox->SelectedIndex = 1; // Default to "Normal"
        dialog->Controls->Add(priorityComboBox);

        // Message Label
        System::Windows::Forms::Label^ messageLabel = gcnew System::Windows::Forms::Label();
        messageLabel->Text = L"Message:";
        messageLabel->Location = System::Drawing::Point(20, 50);
        messageLabel->Size = System::Drawing::Size(50, 20);
        dialog->Controls->Add(messageLabel);

        // Message TextBox
        messageTextBox = gcnew System::Windows::Forms::TextBox();
        messageTextBox->Location = System::Drawing::Point(80, 47);
        messageTextBox->Size = System::Drawing::Size(150, 60);
        messageTextBox->Multiline = true;
        dialog->Controls->Add(messageTextBox);

        // OK Button
        System::Windows::Forms::Button^ okButton = gcnew System::Windows::Forms::Button();
        okButton->Text = L"OK";
        okButton->Location = System::Drawing::Point(80, 120);
        okButton->Size = System::Drawing::Size(75, 23);
        okButton->Click += gcnew System::EventHandler(this, &AdminDashboard::okButton_Click);
        dialog->Controls->Add(okButton);

        // Cancel Button
        System::Windows::Forms::Button^ cancelButton = gcnew System::Windows::Forms::Button();
        cancelButton->Text = L"Cancel";
        cancelButton->Location = System::Drawing::Point(165, 120);
        cancelButton->Size = System::Drawing::Size(75, 23);
        cancelButton->Click += gcnew System::EventHandler(this, &AdminDashboard::cancelButton_Click);
        dialog->Controls->Add(cancelButton);

        // Show the dialog and check result
        dialog->ShowDialog();
        if (dialogResult != System::Windows::Forms::DialogResult::OK) {
            return; // User canceled
        }

        // Convert priority to integer
        int priorityValue = 0;
        if (notificationPriority == "High") priorityValue = 3;
        else if (notificationPriority == "Normal") priorityValue = 2;
        else if (notificationPriority == "Low") priorityValue = 1;

        // Check database connection
        if (dbc == NULL) {
            MessageBox::Show("Database connection failed.", "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        // Initialize ODBC statement handle
        SQLHSTMT hstmt;
        SQLRETURN retcode;

        // Allocate statement handle
        retcode = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &hstmt);
        if (!SQL_SUCCEEDED(retcode)) {
            MessageBox::Show("Failed to allocate statement handle.", "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        // Prepare SQL query
        String^ query = "INSERT INTO Notifications (Priority, Message) VALUES (?, ?)";
        SQLWCHAR* sqlQuery = (SQLWCHAR*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalUni(query).ToPointer();

        // Bind parameters
        // Parameter 1: Priority (Integer)
        retcode = SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &priorityValue, 0, nullptr);
        if (!SQL_SUCCEEDED(retcode)) {
            MessageBox::Show("Failed to bind priority parameter.", "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            System::Runtime::InteropServices::Marshal::FreeHGlobal(IntPtr(sqlQuery));
            SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
            return;
        }

        // Parameter 2: Message (Wide String)
        pin_ptr<const WCHAR> messagePtr = PtrToStringChars(notificationMessage);
        SQLLEN messageLengthInBytes = (SQLLEN)(notificationMessage->Length * sizeof(WCHAR));
        retcode = SQLBindParameter(hstmt, 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 500, 0, (SQLPOINTER)messagePtr, 0, &messageLengthInBytes);
        if (!SQL_SUCCEEDED(retcode)) {
            SQLWCHAR sqlState[6] = { 0 };
            SQLINTEGER nativeError = 0;
            SQLWCHAR errorMsg[SQL_MAX_MESSAGE_LENGTH] = { 0 };
            SQLSMALLINT textLength = 0;
            SQLGetDiagRec(SQL_HANDLE_STMT, hstmt, 1, sqlState, &nativeError, errorMsg, SQL_MAX_MESSAGE_LENGTH, &textLength);
            System::String^ errorDetails = gcnew System::String(errorMsg);
            MessageBox::Show("Failed to bind message parameter. Error: " + errorDetails, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            System::Runtime::InteropServices::Marshal::FreeHGlobal(IntPtr(sqlQuery));
            SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
            return;
        }

        // Execute the query
        retcode = SQLExecDirect(hstmt, sqlQuery, SQL_NTS);
        if (SQL_SUCCEEDED(retcode)) {
            MessageBox::Show("Notification added successfully!", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else {
            SQLWCHAR sqlState[6] = { 0 };
            SQLINTEGER nativeError = 0;
            SQLWCHAR errorMsg[SQL_MAX_MESSAGE_LENGTH] = { 0 };
            SQLSMALLINT textLength = 0;
            SQLGetDiagRec(SQL_HANDLE_STMT, hstmt, 1, sqlState, &nativeError, errorMsg, SQL_MAX_MESSAGE_LENGTH, &textLength);
            System::String^ errorDetails = gcnew System::String(errorMsg);
            MessageBox::Show("Failed to insert notification. Error: " + errorDetails, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }

        // Cleanup
        System::Runtime::InteropServices::Marshal::FreeHGlobal(IntPtr(sqlQuery));
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
    }




    private: System::Void label4_Click(System::Object^ sender, System::EventArgs^ e) {
    }
    private: System::Void AdminDashboard_Load(System::Object^ sender, System::EventArgs^ e) {
    }





           
		   // finalize orderBookings function
private: System::Void button11_Click(System::Object^ sender, System::EventArgs^ e) {
    // Clear the DataGridView
    this->dataGridView2->Rows->Clear();
    this->dataGridView2->Columns->Clear();

    try {
        SQLRETURN ret;

        if (this->dbc == NULL) {
            MessageBox::Show("Error: Database connection is not initialized.", "Error");
            return;
        }

        if (trainNum == 0) {
            MessageBox::Show("Error: TrainNum is not set.", "Error");
            return;
        }

        std::wstring trainNumW = std::to_wstring(trainNum);
        SQLINTEGER trainNumInt = trainNum; // Convert to integer for binding

        // Call finalizeTrainBookings
        AlgoTrainguiAdmin::finalizeTrainBookings(this->dbc, trainNumW);

        // Debug: Fetch and log customers marked as done (temporary, to verify)
        SQLHSTMT debugStmt;
        ret = SQLAllocHandle(SQL_HANDLE_STMT, this->dbc, &debugStmt);
        if (SQL_SUCCEEDED(ret)) {
            std::wstring debugQuery = L"SELECT CustomerID FROM Customers WHERE done = 1";
            ret = SQLPrepare(debugStmt, (SQLWCHAR*)debugQuery.c_str(), SQL_NTS);
            if (SQL_SUCCEEDED(ret)) {
                ret = SQLExecute(debugStmt);
                if (SQL_SUCCEEDED(ret)) {
                    String^ debugMsg = "Debug: Customers marked as done: ";
                    bool first = true;
                    SQLINTEGER customerId;
                    SQLLEN indCustomerId;
                    while (SQL_SUCCEEDED(SQLFetch(debugStmt))) {
                        SQLGetData(debugStmt, 1, SQL_C_LONG, &customerId, 0, &indCustomerId);
                        if (indCustomerId == SQL_NULL_DATA) continue;
                        if (!first) debugMsg += ", ";
                        debugMsg += customerId.ToString();
                        first = false;
                    }
                    /*MessageBox::Show(debugMsg, "Debug Info");*/
                }
            }
            SQLFreeHandle(SQL_HANDLE_STMT, debugStmt);
        }

        // Step 1: Fetch the train's capacity
        SQLHSTMT stmt;
        ret = SQLAllocHandle(SQL_HANDLE_STMT, this->dbc, &stmt);
        if (!SQL_SUCCEEDED(ret)) {
            MessageBox::Show("Error: Failed to allocate statement handle.", "Error");
            return;
        }

        std::wstring trainQuery = L"SELECT Capacity FROM TrainNum WHERE TrainNum = ?";
        ret = SQLPrepare(stmt, (SQLWCHAR*)trainQuery.c_str(), SQL_NTS);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(stmt, SQL_HANDLE_STMT);
            MessageBox::Show("Error: Failed to prepare train query.", "Error");
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        SQLLEN paramLen = sizeof(SQLINTEGER);
        ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &trainNumInt, 0, &paramLen);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(stmt, SQL_HANDLE_STMT);
            MessageBox::Show("Error: Failed to bind TrainNum parameter.", "Error");
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        ret = SQLExecute(stmt);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(stmt, SQL_HANDLE_STMT);
            MessageBox::Show("Error: Failed to execute train query.", "Error");
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        SQLINTEGER trainCapacity = 0;
        SQLLEN indTrainCapacity;
        if (SQL_SUCCEEDED(SQLFetch(stmt))) {
            SQLGetData(stmt, 1, SQL_C_LONG, &trainCapacity, 0, &indTrainCapacity);
            if (indTrainCapacity == SQL_NULL_DATA) {
                MessageBox::Show("Error: Train capacity is NULL.", "Error");
                SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                return;
            }
        }
        else {
            MessageBox::Show("Error: Train not found.", "Error");
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }
        SQLFreeHandle(SQL_HANDLE_STMT, stmt);

        // Step 2: Fetch orders for customers marked as done
        ret = SQLAllocHandle(SQL_HANDLE_STMT, this->dbc, &stmt);
        if (!SQL_SUCCEEDED(ret)) {
            MessageBox::Show("Error: Failed to allocate statement handle.", "Error");
            return;
        }

        std::wstring query = L"SELECT CustomerID, Priority, Capacity FROM Orders WHERE TrainNum = ? AND CustomerID IN (SELECT CustomerID FROM Customers WHERE done = 1) ORDER BY Priority DESC, OrderID ASC";
        ret = SQLPrepare(stmt, (SQLWCHAR*)query.c_str(), SQL_NTS);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(stmt, SQL_HANDLE_STMT);
            MessageBox::Show("Error: Failed to prepare query.", "Error");
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &trainNumInt, 0, &paramLen);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(stmt, SQL_HANDLE_STMT);
            MessageBox::Show("Error: Failed to bind TrainNum parameter.", "Error");
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        ret = SQLExecute(stmt);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(stmt, SQL_HANDLE_STMT);
            MessageBox::Show("Error: Failed to execute query.", "Error");
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        // Step 3: Set up DataGridView columns
        this->dataGridView2->Columns->Add("CustomerID", "CustomerID");
        this->dataGridView2->Columns->Add("Priority", "Priority");
        this->dataGridView2->Columns->Add("Capacity", "Capacity");

        // Step 4: Populate DataGridView while respecting the train's capacity
        SQLINTEGER totalCapacity = 0;
        int customerId, priority, capacity;
        SQLLEN indCustomerId, indPriority, indCapacity;
        bool hasOrders = false;

        while (SQL_SUCCEEDED(SQLFetch(stmt))) {
            SQLGetData(stmt, 1, SQL_C_LONG, &customerId, 0, &indCustomerId);
            if (indCustomerId == SQL_NULL_DATA) continue;
            SQLGetData(stmt, 2, SQL_C_LONG, &priority, 0, &indPriority);
            if (indPriority == SQL_NULL_DATA) continue;
            SQLGetData(stmt, 3, SQL_C_LONG, &capacity, 0, &indCapacity);
            if (indCapacity == SQL_NULL_DATA) continue;

            if (totalCapacity + capacity <= trainCapacity) {
                totalCapacity += capacity;
                hasOrders = true;
                this->dataGridView2->Rows->Add(customerId.ToString(), priority.ToString(), capacity.ToString());
            }
        }

        if (!hasOrders) {
            MessageBox::Show("No finalized orders found for this train.", "Info");
        }

        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    }
    catch (const std::exception& ex) {
        std::string errorMsg = ex.what();
        MessageBox::Show("Error: " + gcnew String(errorMsg.c_str()), "Error");
    }
    catch (...) {
        MessageBox::Show("Error: An unexpected error occurred.", "Error");
    }
}




private: System::Void button13_Click(System::Object^ sender, System::EventArgs^ e) {
    // proccess
    Process::Start("C:\\Users\\3mr\\Desktop\\Project4\\x64\\Debug\\Project4.exe");
                  //C:\Users\3mr\Desktop\Project4\x64\Debug
}
};
}