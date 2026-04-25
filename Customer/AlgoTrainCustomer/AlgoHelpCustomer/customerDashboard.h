#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <sqltypes.h>
#include <msclr/marshal_cppstd.h>
#include <msclr/marshal_cppstd.h>
#include <string>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <msclr/marshal_cppstd.h>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>
#include <utility>
#include <string>
#include <locale>
#include <codecvt>
#include <algorithm> 
//#include "login.h"  show
#include <sstream>
 // process
extern SQLINTEGER idd;
struct Path {
    std::vector<std::wstring> stations;
    std::vector<std::wstring> trains;
};
struct TrainNode {
    int favId;
    int trainNum;
    TrainNode* next;
    TrainNode(int id, int num) : favId(id), trainNum(num), next(nullptr) {}
};


struct ComplaintTypeInfo {
    std::wstring typeName;
    int priority;
};
 //Stack class to manage favorite trains


class TrainStack {
private:
    TrainNode* top;

public:
    TrainStack() : top(nullptr) {}
    ~TrainStack() {
        while (!isEmpty()) {
            pop();
        }
    }

    // Push a new train to the top of the stack  location
    void push(int favId, int trainNum) {
        TrainNode* newNode = new TrainNode(favId, trainNum);
        newNode->next = top;
        top = newNode;
    }

    // Pop the top train from the stack
    void pop() {
        if (isEmpty()) return;
        TrainNode* temp = top;
        top = top->next;
        delete temp;
    }

    // Check if the stack is empty
    bool isEmpty() const {
        return top == nullptr;
    }

    // Fill DataTable with stack contents, inserting at the beginning for LIFO
    void fillDataTable(System::Data::DataTable^ dataTable) {
        TrainNode* current = top;
        while (current != nullptr) {
            // Insert at the beginning to ensure LIFO order in DataGridView   button2_Click
            System::Data::DataRow^ row = dataTable->NewRow();
            row[0] = current->favId;
            row[1] = current->trainNum.ToString();
            dataTable->Rows->InsertAt(row, 0);
            current = current->next;
        }
    }
};


// Assuming Notification and NotificationStack classes are defined here or in a header
class Notification {
public:
    std::wstring message;
    int priority;

    Notification(const std::wstring& msg = L"", int prio = 0)
        : message(msg), priority(prio) {
    }


    std::wstring toString() const {
        std::wstring priorityStr;
        switch (priority) {
        case 3: priorityStr = L"High"; break;
        case 2: priorityStr = L"Normal"; break;
        case 1: priorityStr = L"Low"; break;
        default: priorityStr = L"Unknown"; break;
        }
        return L"[" + priorityStr + L"] " + message;
    }
};

class NotificationStack {
private:
    struct Node {
        Notification data;
        Node* next;
        Node(const Notification& notificationData, Node* nextNode = nullptr)
            : data(notificationData), next(nextNode) {
        }
    };

    Node* head;
    int count;

public:
    NotificationStack() : head(nullptr), count(0) {}

    ~NotificationStack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(const Notification& notificationData) {
        Node* newNode = new Node(notificationData, head);
        head = newNode;
        count++;
    }

    void pop() {
        if (isEmpty()) {
            throw std::runtime_error("Stack underflow: cannot pop from empty stack.");
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        count--;
    }

    Notification& top() {
        if (isEmpty()) {
            throw std::runtime_error("Stack empty: cannot get top element.");
        }
        return head->data;
    }

    const Notification& top() const {
        if (isEmpty()) {
            throw std::runtime_error("Stack empty: cannot get top element.");
        }
        return head->data;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int getSize() const {
        return count;
    }

    NotificationStack(const NotificationStack&) = delete;
    NotificationStack& operator=(const NotificationStack&) = delete;
};

// In a header file (e.g., Notification.h)
inline bool compareNotificationsByPriority(const Notification& a, const Notification& b) {
    return a.priority < b.priority;
}



struct TrainInfoW {
    std::wstring trainNum;
    int speed = 0;
    int duration = 0;
    int distance = 0;
    double ratee = 0.0;
    int sumOfCustomers = 0;
};





































#pragma once

namespace AlgoHelpCustomer {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Collections::Generic;
    using namespace msclr::interop;
    using namespace msclr::interop;
    using namespace System::Runtime::InteropServices;
    using namespace System::Diagnostics;


    public ref class customerDashboard : public System::Windows::Forms::Form
    {



    private:
        TextBox^ messageInput; // Global to access in sendBtn_Click
        TextBox^ chatDisplay;  // Global to update chat messages
    private: System::Windows::Forms::Label^ label3;
    private: System::Windows::Forms::Button^ rqs_btn;

    private: System::Windows::Forms::Label^ label9;
    private: System::Windows::Forms::Button^ button12;

    private: System::Windows::Forms::ListBox^ ListBox11;
    private: System::Windows::Forms::Button^ button6;
    private: System::Windows::Forms::Button^ button13;
    private: System::Windows::Forms::DataGridView^ dataGridView3;
    private: System::Windows::Forms::Button^ button14;
    private: System::Windows::Forms::Button^ button15;

           String^ currentTrainNum; // Global to store current train number

        // Helper function to load and display messages for the current train
    private: void LoadChatMessages() {
        if (String::IsNullOrEmpty(currentTrainNum)) return;
SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
        
        SQLHENV henv;
        SQLHDBC hdbc;
        SQLHSTMT hstmt;
        SQLRETURN retcode;

        SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv);
        SQLSetEnvAttr(henv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
        SQLAllocHandle(SQL_HANDLE_DBC, henv, &hdbc);

        retcode = SQLDriverConnect(hdbc, nullptr, connStr, SQL_NTS, nullptr, 0, nullptr, SQL_DRIVER_NOPROMPT);

        if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
            SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &hstmt);

            String^ query = "SELECT Message FROM Chat WHERE TrainNum = ? ORDER BY ChatID"; // Assuming an ID column for ordering
            SQLWCHAR* sqlQuery = (SQLWCHAR*)(void*)Marshal::StringToHGlobalUni(query).ToPointer();

            IntPtr trainPtr = Marshal::StringToHGlobalUni(currentTrainNum);
            SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, currentTrainNum->Length, 0,
                (SQLPOINTER)trainPtr.ToPointer(), 0, nullptr);

            retcode = SQLExecDirect(hstmt, sqlQuery, SQL_NTS);

            if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
                chatDisplay->Text = ""; // Clear existing messages
                SQLWCHAR messageBuffer[1000];
                while (SQLFetch(hstmt) == SQL_SUCCESS) {
                    SQLGetData(hstmt, 1, SQL_C_WCHAR, messageBuffer, sizeof(messageBuffer), nullptr);
                    chatDisplay->AppendText(gcnew String(messageBuffer) + Environment::NewLine);
                }
            }
            else {
                MessageBox::Show("Failed to load messages.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }

            Marshal::FreeHGlobal(trainPtr);
            Marshal::FreeHGlobal(IntPtr(sqlQuery));
            SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
            SQLDisconnect(hdbc);
        }
        else {
            MessageBox::Show("Database connection failed.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }

        SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
        SQLFreeHandle(SQL_HANDLE_ENV, henv);
    }

    public:
        customerDashboard(void)
        {
            InitializeComponent();
           
            ListBox11->DrawMode = DrawMode::OwnerDrawFixed;
            // Set ListBox to owner-drawn mode for custom colors
            ListBox11->DrawMode = DrawMode::OwnerDrawFixed;
            // Bind DrawItem event handler
            ListBox11->DrawItem += gcnew DrawItemEventHandler(this, &customerDashboard::ListBox11_DrawItem);
            //ListBox11->DrawItem += gcnew DrawItemEventHandler(this, &customerDashboard::ListBox11);
        }

    protected:
        ~customerDashboard()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        // Assume these are defined in your form
        //System::Windows::Forms::Panel^ pn_homepage;
        System::Windows::Forms::Panel^ pn_navbar;
        System::Windows::Forms::Panel^ notifications;
        //System::Windows::Forms::ListBox^ ListBox11;
        System::ComponentModel::Container^ components;

    private: System::Windows::Forms::Panel^ pn_homepage;
    //private: System::Windows::Forms::Panel^ pn_navbar;
    private: System::Windows::Forms::Button^ button1;
    private: System::Windows::Forms::Button^ button7;

    private: System::Windows::Forms::Button^ button5;
    private: System::Windows::Forms::Button^ button4;
    private: System::Windows::Forms::Button^ button3;
    private: System::Windows::Forms::Button^ button2;
    private: System::Windows::Forms::Panel^ scan_id;
    private: System::Windows::Forms::Panel^ trains;
    private: System::Windows::Forms::Panel^ orders;
    private: System::Windows::Forms::Panel^ favourites;
    //private: System::Windows::Forms::Panel^ notifications;
    private: System::Windows::Forms::Panel^ complaints;
    private: System::Windows::Forms::Label^ label1;
    private: System::Windows::Forms::Label^ label2;


    private: System::Windows::Forms::Label^ label4;
    private: System::Windows::Forms::Label^ label5;
    private: System::Windows::Forms::Button^ button8;
    private: System::Windows::Forms::Panel^ home;
    private: System::Windows::Forms::Panel^ panel1;
    private: System::Windows::Forms::Label^ label7;
    private: System::Windows::Forms::ComboBox^ to_cb;
    private: System::Windows::Forms::ComboBox^ from_cb;
    private: System::Windows::Forms::Label^ label8;
    private: System::Windows::Forms::DataGridView^ dataGridView1;
    private: System::Windows::Forms::Button^ show_btn;
    private: System::Windows::Forms::DataGridView^ dataGridView2;
    private: System::Windows::Forms::Button^ button11;
    private: System::Windows::Forms::Button^ button10;
    private: System::Windows::Forms::Button^ button9;


    private:
        //System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle4 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle5 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle6 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle1 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle2 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle3 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(customerDashboard::typeid));
            this->pn_homepage = (gcnew System::Windows::Forms::Panel());
            this->scan_id = (gcnew System::Windows::Forms::Panel());
            this->button6 = (gcnew System::Windows::Forms::Button());
            this->label3 = (gcnew System::Windows::Forms::Label());
            this->button11 = (gcnew System::Windows::Forms::Button());
            this->button10 = (gcnew System::Windows::Forms::Button());
            this->button9 = (gcnew System::Windows::Forms::Button());
            this->orders = (gcnew System::Windows::Forms::Panel());
            this->button12 = (gcnew System::Windows::Forms::Button());
            this->rqs_btn = (gcnew System::Windows::Forms::Button());
            this->label4 = (gcnew System::Windows::Forms::Label());
            this->favourites = (gcnew System::Windows::Forms::Panel());
            this->dataGridView2 = (gcnew System::Windows::Forms::DataGridView());
            this->label5 = (gcnew System::Windows::Forms::Label());
            this->home = (gcnew System::Windows::Forms::Panel());
            this->panel1 = (gcnew System::Windows::Forms::Panel());
            this->label7 = (gcnew System::Windows::Forms::Label());
            this->notifications = (gcnew System::Windows::Forms::Panel());
            this->ListBox11 = (gcnew System::Windows::Forms::ListBox());
            this->label9 = (gcnew System::Windows::Forms::Label());
            this->complaints = (gcnew System::Windows::Forms::Panel());
            this->dataGridView3 = (gcnew System::Windows::Forms::DataGridView());
            this->label1 = (gcnew System::Windows::Forms::Label());
            this->trains = (gcnew System::Windows::Forms::Panel());
            this->show_btn = (gcnew System::Windows::Forms::Button());
            this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
            this->label8 = (gcnew System::Windows::Forms::Label());
            this->to_cb = (gcnew System::Windows::Forms::ComboBox());
            this->from_cb = (gcnew System::Windows::Forms::ComboBox());
            this->label2 = (gcnew System::Windows::Forms::Label());
            this->pn_navbar = (gcnew System::Windows::Forms::Panel());
            this->button14 = (gcnew System::Windows::Forms::Button());
            this->button13 = (gcnew System::Windows::Forms::Button());
            this->button8 = (gcnew System::Windows::Forms::Button());
            this->button7 = (gcnew System::Windows::Forms::Button());
            this->button5 = (gcnew System::Windows::Forms::Button());
            this->button4 = (gcnew System::Windows::Forms::Button());
            this->button3 = (gcnew System::Windows::Forms::Button());
            this->button2 = (gcnew System::Windows::Forms::Button());
            this->button1 = (gcnew System::Windows::Forms::Button());
            this->button15 = (gcnew System::Windows::Forms::Button());
            this->pn_homepage->SuspendLayout();
            this->scan_id->SuspendLayout();
            this->orders->SuspendLayout();
            this->favourites->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView2))->BeginInit();
            this->home->SuspendLayout();
            this->notifications->SuspendLayout();
            this->complaints->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView3))->BeginInit();
            this->trains->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
            this->pn_navbar->SuspendLayout();
            this->SuspendLayout();
            // 
            // pn_homepage
            // 
            this->pn_homepage->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->pn_homepage->Controls->Add(this->notifications);
            this->pn_homepage->Controls->Add(this->complaints);
            this->pn_homepage->Controls->Add(this->trains);
            this->pn_homepage->Controls->Add(this->scan_id);
            this->pn_homepage->Controls->Add(this->orders);
            this->pn_homepage->Controls->Add(this->favourites);
            this->pn_homepage->Controls->Add(this->home);
            this->pn_homepage->Dock = System::Windows::Forms::DockStyle::Fill;
            this->pn_homepage->Location = System::Drawing::Point(277, 0);
            this->pn_homepage->Name = L"pn_homepage";
            this->pn_homepage->Size = System::Drawing::Size(1188, 765);
            this->pn_homepage->TabIndex = 3;
            // 
            // scan_id
            // 
            this->scan_id->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->scan_id->Controls->Add(this->button6);
            this->scan_id->Controls->Add(this->label3);
            this->scan_id->Controls->Add(this->button11);
            this->scan_id->Controls->Add(this->button10);
            this->scan_id->Controls->Add(this->button9);
            this->scan_id->Dock = System::Windows::Forms::DockStyle::Fill;
            this->scan_id->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->scan_id->Location = System::Drawing::Point(0, 0);
            this->scan_id->Name = L"scan_id";
            this->scan_id->Size = System::Drawing::Size(1188, 765);
            this->scan_id->TabIndex = 3;
            // 
            // button6
            // 
            this->button6->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button6->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button6->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button6->FlatAppearance->BorderSize = 0;
            this->button6->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button6->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button6->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button6->Location = System::Drawing::Point(460, 333);
            this->button6->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button6->Name = L"button6";
            this->button6->Size = System::Drawing::Size(254, 51);
            this->button6->TabIndex = 12;
            this->button6->Text = L"Send Problem";
            this->button6->UseVisualStyleBackColor = false;
            this->button6->Click += gcnew System::EventHandler(this, &customerDashboard::button6_Click_1);
            // 
            // label3
            // 
            this->label3->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 24, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label3->Location = System::Drawing::Point(0, 0);
            this->label3->Name = L"label3";
            this->label3->Size = System::Drawing::Size(1188, 150);
            this->label3->TabIndex = 11;
            this->label3->Text = L"Your Favourite Trains";
            this->label3->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // button11
            // 
            this->button11->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button11->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button11->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button11->FlatAppearance->BorderSize = 0;
            this->button11->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button11->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button11->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button11->Location = System::Drawing::Point(460, 190);
            this->button11->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button11->Name = L"button11";
            this->button11->Size = System::Drawing::Size(254, 51);
            this->button11->TabIndex = 10;
            this->button11->Text = L"Join chat Room";
            this->button11->UseVisualStyleBackColor = false;
            this->button11->Click += gcnew System::EventHandler(this, &customerDashboard::button11_Click);
            // 
            // button10
            // 
            this->button10->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button10->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button10->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button10->FlatAppearance->BorderSize = 0;
            this->button10->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button10->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button10->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button10->Location = System::Drawing::Point(830, 190);
            this->button10->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button10->Name = L"button10";
            this->button10->Size = System::Drawing::Size(358, 51);
            this->button10->TabIndex = 9;
            this->button10->Text = L"Rate and comments ";
            this->button10->UseVisualStyleBackColor = false;
            this->button10->Click += gcnew System::EventHandler(this, &customerDashboard::button10_Click);
            // 
            // button9
            // 
            this->button9->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button9->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button9->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button9->FlatAppearance->BorderSize = 0;
            this->button9->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button9->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button9->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button9->Location = System::Drawing::Point(0, 190);
            this->button9->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button9->Name = L"button9";
            this->button9->Size = System::Drawing::Size(302, 51);
            this->button9->TabIndex = 8;
            this->button9->Text = L"VisitedPlanner";
            this->button9->UseVisualStyleBackColor = false;
            this->button9->Click += gcnew System::EventHandler(this, &customerDashboard::button9_Click);
            // 
            // orders
            // 
            this->orders->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->orders->Controls->Add(this->button12);
            this->orders->Controls->Add(this->rqs_btn);
            this->orders->Controls->Add(this->label4);
            this->orders->Dock = System::Windows::Forms::DockStyle::Fill;
            this->orders->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->orders->Location = System::Drawing::Point(0, 0);
            this->orders->Name = L"orders";
            this->orders->Size = System::Drawing::Size(1188, 765);
            this->orders->TabIndex = 6;
            this->orders->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &customerDashboard::orders_Paint);
            // 
            // button12
            // 
            this->button12->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button12->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button12->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button12->FlatAppearance->BorderSize = 0;
            this->button12->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button12->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button12->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button12->Location = System::Drawing::Point(713, 232);
            this->button12->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button12->Name = L"button12";
            this->button12->Size = System::Drawing::Size(319, 51);
            this->button12->TabIndex = 9;
            this->button12->Text = L"Show Status";
            this->button12->UseVisualStyleBackColor = false;
            this->button12->Click += gcnew System::EventHandler(this, &customerDashboard::button12_Click);
            // 
            // rqs_btn
            // 
            this->rqs_btn->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->rqs_btn->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->rqs_btn->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rqs_btn->FlatAppearance->BorderSize = 0;
            this->rqs_btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->rqs_btn->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->rqs_btn->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->rqs_btn->Location = System::Drawing::Point(157, 232);
            this->rqs_btn->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->rqs_btn->Name = L"rqs_btn";
            this->rqs_btn->Size = System::Drawing::Size(319, 51);
            this->rqs_btn->TabIndex = 8;
            this->rqs_btn->Text = L"Add Request";
            this->rqs_btn->UseVisualStyleBackColor = false;
            this->rqs_btn->Click += gcnew System::EventHandler(this, &customerDashboard::rqs_btn_Click);
            // 
            // label4
            // 
            this->label4->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 28.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label4->Location = System::Drawing::Point(0, 0);
            this->label4->Name = L"label4";
            this->label4->Size = System::Drawing::Size(1185, 141);
            this->label4->TabIndex = 0;
            this->label4->Text = L"Orders";
            this->label4->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // favourites
            // 
            this->favourites->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->favourites->Controls->Add(this->dataGridView2);
            this->favourites->Controls->Add(this->label5);
            this->favourites->Dock = System::Windows::Forms::DockStyle::Fill;
            this->favourites->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->favourites->Location = System::Drawing::Point(0, 0);
            this->favourites->Name = L"favourites";
            this->favourites->Size = System::Drawing::Size(1188, 765);
            this->favourites->TabIndex = 5;
            // 
            // dataGridView2
            // 
            this->dataGridView2->AllowUserToAddRows = false;
            this->dataGridView2->AllowUserToDeleteRows = false;
            this->dataGridView2->BackgroundColor = System::Drawing::Color::Black;
            this->dataGridView2->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->dataGridView2->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::Sunken;
            dataGridViewCellStyle4->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle4->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(40)), static_cast<System::Int32>(static_cast<System::Byte>(40)),
                static_cast<System::Int32>(static_cast<System::Byte>(40)));
            dataGridViewCellStyle4->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            dataGridViewCellStyle4->ForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle4->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle4->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle4->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
            this->dataGridView2->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle4;
            this->dataGridView2->ColumnHeadersHeight = 40;
            dataGridViewCellStyle5->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle5->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(45)), static_cast<System::Int32>(static_cast<System::Byte>(45)),
                static_cast<System::Int32>(static_cast<System::Byte>(48)));
            dataGridViewCellStyle5->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            dataGridViewCellStyle5->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            dataGridViewCellStyle5->SelectionBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(70)),
                static_cast<System::Int32>(static_cast<System::Byte>(70)), static_cast<System::Int32>(static_cast<System::Byte>(70)));
            dataGridViewCellStyle5->SelectionForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle5->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
            this->dataGridView2->DefaultCellStyle = dataGridViewCellStyle5;
            this->dataGridView2->EnableHeadersVisualStyles = false;
            this->dataGridView2->GridColor = System::Drawing::Color::Black;
            this->dataGridView2->Location = System::Drawing::Point(91, 232);
            this->dataGridView2->Name = L"dataGridView2";
            this->dataGridView2->ReadOnly = true;
            dataGridViewCellStyle6->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle6->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(30)), static_cast<System::Int32>(static_cast<System::Byte>(30)),
                static_cast<System::Int32>(static_cast<System::Byte>(30)));
            dataGridViewCellStyle6->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            dataGridViewCellStyle6->ForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle6->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle6->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle6->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
            this->dataGridView2->RowHeadersDefaultCellStyle = dataGridViewCellStyle6;
            this->dataGridView2->RowHeadersWidth = 40;
            this->dataGridView2->RowTemplate->Height = 30;
            this->dataGridView2->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dataGridView2->Size = System::Drawing::Size(1054, 442);
            this->dataGridView2->TabIndex = 7;
            this->dataGridView2->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &customerDashboard::dataGridView2_CellContentClick);
            // 
            // label5
            // 
            this->label5->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 24, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label5->Location = System::Drawing::Point(0, 0);
            this->label5->Name = L"label5";
            this->label5->Size = System::Drawing::Size(1188, 150);
            this->label5->TabIndex = 1;
            this->label5->Text = L"Your Favourite Trains";
            this->label5->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // home
            // 
            this->home->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->home->Controls->Add(this->panel1);
            this->home->Controls->Add(this->label7);
            this->home->Dock = System::Windows::Forms::DockStyle::Fill;
            this->home->Location = System::Drawing::Point(0, 0);
            this->home->Name = L"home";
            this->home->Size = System::Drawing::Size(1188, 765);
            this->home->TabIndex = 9;
            // 
            // panel1
            // 
            this->panel1->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"panel1.BackgroundImage")));
            this->panel1->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Zoom;
            this->panel1->Location = System::Drawing::Point(0, 0);
            this->panel1->Name = L"panel1";
            this->panel1->Size = System::Drawing::Size(1188, 328);
            this->panel1->TabIndex = 1;
            // 
            // label7
            // 
            this->label7->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->label7->Location = System::Drawing::Point(3, 371);
            this->label7->Name = L"label7";
            this->label7->Size = System::Drawing::Size(1185, 63);
            this->label7->TabIndex = 0;
            this->label7->Text = L"Welcome to AlgoTrain – Your Smart Railway Companion!";
            this->label7->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // notifications
            // 
            this->notifications->BackColor = System::Drawing::Color::Black;
            this->notifications->Controls->Add(this->button15);
            this->notifications->Controls->Add(this->ListBox11);
            this->notifications->Controls->Add(this->label9);
            this->notifications->Dock = System::Windows::Forms::DockStyle::Fill;
            this->notifications->Location = System::Drawing::Point(0, 0);
            this->notifications->Name = L"notifications";
            this->notifications->Size = System::Drawing::Size(1188, 765);
            this->notifications->TabIndex = 4;
            this->notifications->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &customerDashboard::notifications_Paint);
            // 
            // ListBox11
            // 
            this->ListBox11->BackColor = System::Drawing::SystemColors::InactiveCaptionText;
            this->ListBox11->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->ListBox11->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 19.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->ListBox11->ForeColor = System::Drawing::SystemColors::InactiveBorder;
            this->ListBox11->FormattingEnabled = true;
            this->ListBox11->ItemHeight = 38;
            this->ListBox11->Location = System::Drawing::Point(298, 180);
            this->ListBox11->Name = L"ListBox11";
            this->ListBox11->Size = System::Drawing::Size(631, 418);
            this->ListBox11->TabIndex = 30;
            // 
            // label9
            // 
            this->label9->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 28.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label9->ForeColor = System::Drawing::SystemColors::ButtonFace;
            this->label9->Location = System::Drawing::Point(9, 15);
            this->label9->Name = L"label9";
            this->label9->Size = System::Drawing::Size(1185, 141);
            this->label9->TabIndex = 2;
            this->label9->Text = L"Notifications";
            this->label9->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // complaints
            // 
            this->complaints->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->complaints->Controls->Add(this->dataGridView3);
            this->complaints->Controls->Add(this->label1);
            this->complaints->Dock = System::Windows::Forms::DockStyle::Fill;
            this->complaints->Location = System::Drawing::Point(0, 0);
            this->complaints->Name = L"complaints";
            this->complaints->Size = System::Drawing::Size(1188, 765);
            this->complaints->TabIndex = 8;
            // 
            // dataGridView3
            // 
            this->dataGridView3->AllowUserToAddRows = false;
            this->dataGridView3->AllowUserToDeleteRows = false;
            this->dataGridView3->BackgroundColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->dataGridView3->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dataGridView3->GridColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->dataGridView3->Location = System::Drawing::Point(199, 221);
            this->dataGridView3->Name = L"dataGridView3";
            this->dataGridView3->ReadOnly = true;
            this->dataGridView3->RowHeadersWidth = 51;
            this->dataGridView3->RowTemplate->Height = 24;
            this->dataGridView3->Size = System::Drawing::Size(946, 395);
            this->dataGridView3->TabIndex = 1;
            // 
            // label1
            // 
            this->label1->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 19.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label1->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->label1->Location = System::Drawing::Point(0, 0);
            this->label1->Name = L"label1";
            this->label1->Size = System::Drawing::Size(1185, 165);
            this->label1->TabIndex = 0;
            this->label1->Text = L"Top Trains";
            this->label1->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // trains
            // 
            this->trains->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->trains->Controls->Add(this->show_btn);
            this->trains->Controls->Add(this->dataGridView1);
            this->trains->Controls->Add(this->label8);
            this->trains->Controls->Add(this->to_cb);
            this->trains->Controls->Add(this->from_cb);
            this->trains->Controls->Add(this->label2);
            this->trains->Dock = System::Windows::Forms::DockStyle::Fill;
            this->trains->Location = System::Drawing::Point(0, 0);
            this->trains->Name = L"trains";
            this->trains->Size = System::Drawing::Size(1188, 765);
            this->trains->TabIndex = 7;
            // 
            // show_btn
            // 
            this->show_btn->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->show_btn->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->show_btn->Cursor = System::Windows::Forms::Cursors::Hand;
            this->show_btn->FlatAppearance->BorderSize = 0;
            this->show_btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->show_btn->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->show_btn->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->show_btn->Location = System::Drawing::Point(503, 221);
            this->show_btn->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->show_btn->Name = L"show_btn";
            this->show_btn->Size = System::Drawing::Size(211, 51);
            this->show_btn->TabIndex = 5;
            this->show_btn->Text = L"Show";
            this->show_btn->UseVisualStyleBackColor = false;
            this->show_btn->Click += gcnew System::EventHandler(this, &customerDashboard::show_btn_Click);
            // 
            // dataGridView1
            // 
            this->dataGridView1->AllowUserToAddRows = false;
            this->dataGridView1->AllowUserToDeleteRows = false;
            this->dataGridView1->BackgroundColor = System::Drawing::Color::Black;
            this->dataGridView1->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->dataGridView1->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::Sunken;
            dataGridViewCellStyle1->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(40)), static_cast<System::Int32>(static_cast<System::Byte>(40)),
                static_cast<System::Int32>(static_cast<System::Byte>(40)));
            dataGridViewCellStyle1->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            dataGridViewCellStyle1->ForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle1->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle1->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle1->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
            this->dataGridView1->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
            this->dataGridView1->ColumnHeadersHeight = 29;
            dataGridViewCellStyle2->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle2->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(45)), static_cast<System::Int32>(static_cast<System::Byte>(45)),
                static_cast<System::Int32>(static_cast<System::Byte>(48)));
            dataGridViewCellStyle2->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            dataGridViewCellStyle2->ForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle2->SelectionBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(70)),
                static_cast<System::Int32>(static_cast<System::Byte>(70)), static_cast<System::Int32>(static_cast<System::Byte>(70)));
            dataGridViewCellStyle2->SelectionForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle2->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
            this->dataGridView1->DefaultCellStyle = dataGridViewCellStyle2;
            this->dataGridView1->EnableHeadersVisualStyles = false;
            this->dataGridView1->GridColor = System::Drawing::Color::Black;
            this->dataGridView1->Location = System::Drawing::Point(309, 301);
            this->dataGridView1->Name = L"dataGridView1";
            this->dataGridView1->ReadOnly = true;
            dataGridViewCellStyle3->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle3->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(30)), static_cast<System::Int32>(static_cast<System::Byte>(30)),
                static_cast<System::Int32>(static_cast<System::Byte>(30)));
            dataGridViewCellStyle3->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            dataGridViewCellStyle3->ForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle3->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle3->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle3->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
            this->dataGridView1->RowHeadersDefaultCellStyle = dataGridViewCellStyle3;
            this->dataGridView1->RowHeadersWidth = 40;
            this->dataGridView1->RowTemplate->Height = 35;
            this->dataGridView1->RowTemplate->ReadOnly = true;
            this->dataGridView1->RowTemplate->Resizable = System::Windows::Forms::DataGridViewTriState::False;
            this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dataGridView1->Size = System::Drawing::Size(620, 442);
            this->dataGridView1->TabIndex = 6;
            this->dataGridView1->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &customerDashboard::dataGridView1_CellContentClick);
            // 
            // label8
            // 
            this->label8->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->label8->Location = System::Drawing::Point(6, 156);
            this->label8->Name = L"label8";
            this->label8->Size = System::Drawing::Size(284, 37);
            this->label8->TabIndex = 3;
            this->label8->Text = L"Choose Your Path";
            // 
            // to_cb
            // 
            this->to_cb->FormattingEnabled = true;
            this->to_cb->Items->AddRange(gcnew cli::array< System::Object^  >(34) {
                L"Alexandria", L"Sidi Gaber", L"Tanta", L"Cairo", L"El Wasta",
                    L"El Fashn", L"Beni Suef", L"Maghagha", L"Mallawi", L"Minya", L"Asyut", L"Sohag", L"El Maragha", L"El Monshaa", L"Tahta", L"El Sebaeya",
                    L"Girga", L"El Balyana", L"Abu Tesht", L"Nag Hammadi", L"Farshut", L"Qena", L"Qus", L"Dishna", L"Qeft", L"Luxor", L"Armant",
                    L"Esna", L"Edfu", L"Selwa", L"Kom Ombo", L"Daraw", L"Kalabsha", L"Aswan"
            });
            this->to_cb->Location = System::Drawing::Point(713, 153);
            this->to_cb->Name = L"to_cb";
            this->to_cb->Size = System::Drawing::Size(162, 40);
            this->to_cb->TabIndex = 2;
            this->to_cb->Text = L"To";
            this->to_cb->SelectedIndexChanged += gcnew System::EventHandler(this, &customerDashboard::to_cb_SelectedIndexChanged);
            // 
            // from_cb
            // 
            this->from_cb->FormattingEnabled = true;
            this->from_cb->Items->AddRange(gcnew cli::array< System::Object^  >(34) {
                L"Alexandria", L"Sidi Gaber", L"Tanta", L"Cairo",
                    L"El Wasta", L"El Fashn", L"Beni Suef", L"Maghagha", L"Mallawi", L"Minya", L"Asyut", L"Sohag", L"El Maragha", L"El Monshaa",
                    L"Tahta", L"El Sebaeya", L"Girga", L"El Balyana", L"Abu Tesht", L"Nag Hammadi", L"Farshut", L"Qena", L"Qus", L"Dishna", L"Qeft",
                    L"Luxor", L"Armant", L"Esna", L"Edfu", L"Selwa", L"Kom Ombo", L"Daraw", L"Kalabsha", L"Aswan"
            });
            this->from_cb->Location = System::Drawing::Point(345, 153);
            this->from_cb->Name = L"from_cb";
            this->from_cb->Size = System::Drawing::Size(162, 40);
            this->from_cb->TabIndex = 1;
            this->from_cb->Text = L"From";
            this->from_cb->SelectedIndexChanged += gcnew System::EventHandler(this, &customerDashboard::comboBox1_SelectedIndexChanged);
            // 
            // label2
            // 
            this->label2->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 25.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label2->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->label2->Location = System::Drawing::Point(0, 29);
            this->label2->Name = L"label2";
            this->label2->Size = System::Drawing::Size(1194, 80);
            this->label2->TabIndex = 0;
            this->label2->Text = L"Trains";
            this->label2->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // pn_navbar
            // 
            this->pn_navbar->BackColor = System::Drawing::Color::Black;
            this->pn_navbar->Controls->Add(this->button14);
            this->pn_navbar->Controls->Add(this->button13);
            this->pn_navbar->Controls->Add(this->button8);
            this->pn_navbar->Controls->Add(this->button7);
            this->pn_navbar->Controls->Add(this->button5);
            this->pn_navbar->Controls->Add(this->button4);
            this->pn_navbar->Controls->Add(this->button3);
            this->pn_navbar->Controls->Add(this->button2);
            this->pn_navbar->Controls->Add(this->button1);
            this->pn_navbar->Dock = System::Windows::Forms::DockStyle::Left;
            this->pn_navbar->Location = System::Drawing::Point(0, 0);
            this->pn_navbar->Name = L"pn_navbar";
            this->pn_navbar->Size = System::Drawing::Size(277, 765);
            this->pn_navbar->TabIndex = 2;
            // 
            // button14
            // 
            this->button14->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button14->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button14->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button14->FlatAppearance->BorderSize = 0;
            this->button14->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button14->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button14->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button14.Image")));
            this->button14->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button14->Location = System::Drawing::Point(26, 591);
            this->button14->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button14->Name = L"button14";
            this->button14->Size = System::Drawing::Size(245, 51);
            this->button14->TabIndex = 9;
            this->button14->Text = L"Rukhsah";
            this->button14->UseVisualStyleBackColor = false;
            this->button14->Click += gcnew System::EventHandler(this, &customerDashboard::button14_Click);
            // 
            // button13
            // 
            this->button13->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button13->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button13->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button13->FlatAppearance->BorderSize = 0;
            this->button13->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button13->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button13->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button13.Image")));
            this->button13->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button13->Location = System::Drawing::Point(26, 524);
            this->button13->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button13->Name = L"button13";
            this->button13->Size = System::Drawing::Size(245, 51);
            this->button13->TabIndex = 8;
            this->button13->Text = L"Top Trains";
            this->button13->UseVisualStyleBackColor = false;
            this->button13->Click += gcnew System::EventHandler(this, &customerDashboard::button13_Click);
            // 
            // button8
            // 
            this->button8->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button8->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button8->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button8->FlatAppearance->BorderSize = 0;
            this->button8->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button8->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button8->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button8.Image")));
            this->button8->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button8->Location = System::Drawing::Point(34, 41);
            this->button8->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button8->Name = L"button8";
            this->button8->Size = System::Drawing::Size(211, 51);
            this->button8->TabIndex = 7;
            this->button8->Text = L"Home";
            this->button8->UseVisualStyleBackColor = false;
            this->button8->Click += gcnew System::EventHandler(this, &customerDashboard::button8_Click);
            // 
            // button7
            // 
            this->button7->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button7->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button7->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button7->FlatAppearance->BorderSize = 0;
            this->button7->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button7->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button7->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button7.Image")));
            this->button7->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button7->Location = System::Drawing::Point(29, 668);
            this->button7->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button7->Name = L"button7";
            this->button7->Size = System::Drawing::Size(211, 51);
            this->button7->TabIndex = 6;
            this->button7->Text = L"LogOut";
            this->button7->UseVisualStyleBackColor = false;
            this->button7->Click += gcnew System::EventHandler(this, &customerDashboard::button7_Click);
            // 
            // button5
            // 
            this->button5->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button5->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button5->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button5->FlatAppearance->BorderSize = 0;
            this->button5->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button5->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button5->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button5.Image")));
            this->button5->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button5->Location = System::Drawing::Point(26, 450);
            this->button5->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button5->Name = L"button5";
            this->button5->Size = System::Drawing::Size(245, 51);
            this->button5->TabIndex = 4;
            this->button5->Text = L"Notifications";
            this->button5->UseVisualStyleBackColor = false;
            this->button5->Click += gcnew System::EventHandler(this, &customerDashboard::button5_Click);
            // 
            // button4
            // 
            this->button4->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button4->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button4->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button4->FlatAppearance->BorderSize = 0;
            this->button4->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button4->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button4->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button4.Image")));
            this->button4->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button4->Location = System::Drawing::Point(26, 371);
            this->button4->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button4->Name = L"button4";
            this->button4->Size = System::Drawing::Size(239, 51);
            this->button4->TabIndex = 3;
            this->button4->Text = L"Favourites";
            this->button4->UseVisualStyleBackColor = false;
            this->button4->Click += gcnew System::EventHandler(this, &customerDashboard::button4_Click);
            // 
            // button3
            // 
            this->button3->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button3->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button3->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button3->FlatAppearance->BorderSize = 0;
            this->button3->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button3->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button3->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button3.Image")));
            this->button3->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button3->Location = System::Drawing::Point(26, 292);
            this->button3->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button3->Name = L"button3";
            this->button3->Size = System::Drawing::Size(211, 51);
            this->button3->TabIndex = 2;
            this->button3->Text = L"Orders";
            this->button3->UseVisualStyleBackColor = false;
            this->button3->Click += gcnew System::EventHandler(this, &customerDashboard::button3_Click);
            // 
            // button2
            // 
            this->button2->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button2->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button2->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button2->FlatAppearance->BorderSize = 0;
            this->button2->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button2->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button2.Image")));
            this->button2->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button2->Location = System::Drawing::Point(29, 213);
            this->button2->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button2->Name = L"button2";
            this->button2->Size = System::Drawing::Size(211, 51);
            this->button2->TabIndex = 1;
            this->button2->Text = L"Scan Id";
            this->button2->UseVisualStyleBackColor = false;
            this->button2->Click += gcnew System::EventHandler(this, &customerDashboard::button2_Click);
            // 
            // button1
            // 
            this->button1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button1->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button1->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button1->FlatAppearance->BorderSize = 0;
            this->button1->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button1->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button1.Image")));
            this->button1->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button1->Location = System::Drawing::Point(29, 128);
            this->button1->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button1->Name = L"button1";
            this->button1->Size = System::Drawing::Size(211, 51);
            this->button1->TabIndex = 0;
            this->button1->Text = L"Trains";
            this->button1->UseVisualStyleBackColor = false;
            this->button1->Click += gcnew System::EventHandler(this, &customerDashboard::button1_Click);
            // 
            // button15
            // 
            this->button15->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left));
            this->button15->BackColor = System::Drawing::SystemColors::ActiveCaptionText;
            this->button15->Cursor = System::Windows::Forms::Cursors::Hand;
            this->button15->FlatAppearance->BorderSize = 0;
            this->button15->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->button15->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
            this->button15->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"button15.Image")));
            this->button15->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->button15->Location = System::Drawing::Point(713, 175);
            this->button15->Margin = System::Windows::Forms::Padding(3, 25, 3, 3);
            this->button15->Name = L"button15";
            this->button15->Size = System::Drawing::Size(472, 51);
            this->button15->TabIndex = 10;
            this->button15->Text = L"Updated Notifications";
            this->button15->UseVisualStyleBackColor = false;
            this->button15->Click += gcnew System::EventHandler(this, &customerDashboard::button15_Click);
            // 
            // customerDashboard
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(17, 32);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(45)), static_cast<System::Int32>(static_cast<System::Byte>(45)),
                static_cast<System::Int32>(static_cast<System::Byte>(45)));
            this->ClientSize = System::Drawing::Size(1465, 765);
            this->Controls->Add(this->pn_homepage);
            this->Controls->Add(this->pn_navbar);
            this->Font = (gcnew System::Drawing::Font(L"Arial Rounded MT Bold", 16.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->Margin = System::Windows::Forms::Padding(6);
            this->Name = L"customerDashboard";
            this->Text = L"customerDashboard";
            this->Load += gcnew System::EventHandler(this, &customerDashboard::customerDashboard_Load);
            this->pn_homepage->ResumeLayout(false);
            this->scan_id->ResumeLayout(false);
            this->orders->ResumeLayout(false);
            this->favourites->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView2))->EndInit();
            this->home->ResumeLayout(false);
            this->notifications->ResumeLayout(false);
            this->complaints->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView3))->EndInit();
            this->trains->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
            this->pn_navbar->ResumeLayout(false);
            this->ResumeLayout(false);

        }
#pragma endregion

private:
    // Function to escape SQL strings (not used since we’re using parameterized queries, but included as per your code)
    std::string EscapeSQLString(const std::string& input) {
        std::string result = input;
        size_t pos = 0;
        while ((pos = result.find("'", pos)) != std::string::npos) {
            result.insert(pos, "'");
            pos += 2;
        }
        return result;
    }

    void PopulateStationComboBoxes() {
        // Use a modern ODBC driver for better compatibility
        SQLWCHAR connStr[] = L"DRIVER={ODBC Driver 17 for SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
        SQLHENV hEnv;
        SQLHDBC hDbc;
        SQLHSTMT hStmt;
        SQLRETURN ret;

        // Set combo box style to DropDownList to force selection from the list
        from_cb->DropDownStyle = ComboBoxStyle::DropDownList;
        to_cb->DropDownStyle = ComboBoxStyle::DropDownList;

        // Allocate environment handle
        ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
        SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);

        // Allocate connection handle
        ret = SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);
        ret = SQLDriverConnect(hDbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);

        if (!SQL_SUCCEEDED(ret)) {
            MessageBox::Show("Failed to connect to the database for station data.", "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        // Allocate statement handle
        ret = SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

        // Query to fetch station names
        String^ query = "SELECT DISTINCT Station FROM AlgoTrain.dbo.Trains ORDER BY Station";
        IntPtr queryPtr = System::Runtime::InteropServices::Marshal::StringToHGlobalUni(query);
        ret = SQLExecDirect(hStmt, (SQLWCHAR*)(const wchar_t*)queryPtr.ToPointer(), SQL_NTS);
        System::Runtime::InteropServices::Marshal::FreeHGlobal(queryPtr); // Free the memory

        if (!SQL_SUCCEEDED(ret)) {
            MessageBox::Show("Failed to fetch station data.", "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
            SQLDisconnect(hDbc);
            SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
            SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
            return;
        }

        // Clear existing items
        from_cb->Items->Clear();
        to_cb->Items->Clear();

        // Variable to store station name with indicator for truncation/null
        array<wchar_t>^ stationName = (gcnew array<wchar_t>(100));
        pin_ptr<wchar_t> stationNamePtr = &stationName[0];
        SQLLEN cbStationName;

        // Bind column with indicator
        SQLBindCol(hStmt, 1, SQL_C_WCHAR, stationNamePtr, 100 * sizeof(wchar_t), &cbStationName);

        // Fetch and add station names to combo boxes
        while (SQLFetch(hStmt) == SQL_SUCCESS) {
            if (cbStationName == SQL_NULL_DATA) {
                continue; // Skip null values
            }
            if (cbStationName > (100 * sizeof(wchar_t))) {
                MessageBox::Show("Station name truncated due to length exceeding buffer size.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
            String^ name = (gcnew String(stationName))->Trim();
            if (!String::IsNullOrEmpty(name)) {
                from_cb->Items->Add(name);
                to_cb->Items->Add(name);
            }
        }

        // Debug the items added to the combo boxes (only in debug mode)
#if DEBUG
        String^ itemsList = "";
        for each (Object ^ item in from_cb->Items) {
            itemsList += item->ToString() + "\n";
        }
        MessageBox::Show("Stations loaded:\n" + (itemsList != "" ? itemsList : "No stations"),
            "Debug ComboBox Items", MessageBoxButtons::OK);
#endif

        // Clean up
        SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
        SQLDisconnect(hDbc);
        SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);

        // Set default text
        from_cb->Text = L"From";
        to_cb->Text = L"To";

        // Check for no stations
        if (from_cb->Items->Count == 0) {
            MessageBox::Show("No stations found in the database.", "Data Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            show_btn->Enabled = false; // Disable Show button
        }
        // Check for only one station
        else if (from_cb->Items->Count == 1) {
            MessageBox::Show("Only one station is available in the database. Please add more stations to search for routes.",
                "Data Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            show_btn->Enabled = false; // Disable Show button
        }
        else {
            show_btn->Enabled = true; // Enable Show button if multiple stations are available
        }
    }

    System::Void customerDashboard_Load(System::Object^ sender, System::EventArgs^ e) {
        //PopulateStationComboBoxes();
        // Display home panel by default
        pn_homepage->Controls->Clear();
        pn_homepage->Controls->Add(home);
        home->BringToFront();
        home->Show();
        pn_homepage->Show();
        pn_navbar->Show();
    }
        //query

        System::Void label6_Click(System::Object^ sender, System::EventArgs^ e) {
        }

        System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(trains);
            trains->BringToFront();
            trains->Show();
            pn_homepage->Show();
            pn_navbar->Show();
        }

        // Scan QR button handler
     
        // Scan QR button handler
       // Scan QR button handler




//private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
//    pn_homepage->Controls->Clear();
//
//    String^ idInput;
//    do {
//        idInput = Microsoft::VisualBasic::Interaction::InputBox("Enter ID:", "Scan ID", "", -1, -1);
//        if (String::IsNullOrEmpty(idInput)) {
//            MessageBox::Show("ID cannot be empty. Please try again.", "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
//            continue;
//        }
//
//        // Validate ID against database
//        SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
//        SQLHENV henv;
//        SQLHDBC hdbc;
//        SQLHSTMT hstmt;
//        SQLRETURN retcode;
//
//        SQLWCHAR qrCode[256];
//        bool isValid = false;
//
//        SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv);
//        SQLSetEnvAttr(henv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
//        SQLAllocHandle(SQL_HANDLE_DBC, henv, &hdbc);
//
//        retcode = SQLDriverConnect(hdbc, nullptr, connStr, SQL_NTS, nullptr, 0, nullptr, SQL_DRIVER_NOPROMPT);
//
//        if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
//            SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &hstmt);
//
//            String^ query = "SELECT QRCode FROM Barcode WHERE QRCode = ?";
//            SQLWCHAR* sqlQuery = (SQLWCHAR*)(void*)Marshal::StringToHGlobalUni(query).ToPointer();
//
//            IntPtr idPtr = Marshal::StringToHGlobalUni(idInput);
//            SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, idInput->Length, 0,
//                (SQLPOINTER)idPtr.ToPointer(), 0, nullptr);
//
//            retcode = SQLExecDirect(hstmt, sqlQuery, SQL_NTS);
//
//            if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
//                if (SQLFetch(hstmt) == SQL_SUCCESS) {
//                    SQLGetData(hstmt, 1, SQL_C_WCHAR, qrCode, sizeof(qrCode), nullptr);
//                    isValid = true;
//                }
//            }
//
//            Marshal::FreeHGlobal(idPtr);
//            Marshal::FreeHGlobal(IntPtr(sqlQuery));
//            SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
//            SQLDisconnect(hdbc);
//        }
//
//        SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
//        SQLFreeHandle(SQL_HANDLE_ENV, henv);
//
//        if (isValid) {
//            button11->Tag = idInput; // Store ID in button11's Tag
//            pn_homepage->Controls->Clear();
//            pn_homepage->Controls->Add(scan_id); // Assuming scan_id is a panel or control
//            scan_id->BringToFront();
//            scan_id->Show();
//            pn_homepage->Show();
//            pn_navbar->Show();
//            break;
//        }
//        else {
//            MessageBox::Show("Invalid ID. Please try again.", "Validation Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
//        }
//    } while (true);
//}


       private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
           pn_homepage->Controls->Clear();

           String^ idInput;
           do {
               idInput = Microsoft::VisualBasic::Interaction::InputBox("Enter ID:", "Scan ID", "", -1, -1);
               if (String::IsNullOrEmpty(idInput)) {
                   MessageBox::Show("ID cannot be empty. Please try again.", "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                   continue;
               }

               // Initialize ODBC handles
               SQLHENV henv;
               SQLHDBC hdbc;
               SQLHSTMT hstmt;
               SQLRETURN retcode;

               SQLWCHAR qrCode[256];
               SQLWCHAR sqlState[6], errorMsg[SQL_MAX_MESSAGE_LENGTH];
               SQLINTEGER nativeError;
               bool isValid = false;
               int barcodeID = 0;

               SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv);
               SQLSetEnvAttr(henv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
               SQLAllocHandle(SQL_HANDLE_DBC, henv, &hdbc);

               // Connect to database
               SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
               retcode = SQLDriverConnect(hdbc, nullptr, connStr, SQL_NTS, nullptr, 0, nullptr, SQL_DRIVER_NOPROMPT);

               if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
                   SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &hstmt);

                   // Validate against Barcode table and get BarcodeID
                   String^ query = "SELECT QRCode, BarcodeID FROM Barcode WHERE QRCode = ?";
                   SQLWCHAR* sqlQuery = (SQLWCHAR*)(void*)Marshal::StringToHGlobalUni(query).ToPointer();

                   IntPtr idPtr = Marshal::StringToHGlobalUni(idInput);
                   SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, idInput->Length, 0,
                       (SQLPOINTER)idPtr.ToPointer(), 0, nullptr);

                   retcode = SQLExecDirect(hstmt, sqlQuery, SQL_NTS);

                   if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
                       if (SQLFetch(hstmt) == SQL_SUCCESS) {
                           SQLGetData(hstmt, 1, SQL_C_WCHAR, qrCode, sizeof(qrCode), nullptr);
                           SQLGetData(hstmt, 2, SQL_C_LONG, &barcodeID, sizeof(barcodeID), nullptr);
                           isValid = true;
                       }
                   }

                   Marshal::FreeHGlobal(idPtr);
                   Marshal::FreeHGlobal(IntPtr(sqlQuery));
                   SQLFreeHandle(SQL_HANDLE_STMT, hstmt);

                   if (isValid) {
                       if (barcodeID == 0) {
                           MessageBox::Show("Failed to retrieve BarcodeID from Barcode table.", "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                           SQLDisconnect(hdbc);
                           SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
                           SQLFreeHandle(SQL_HANDLE_ENV, henv);
                           continue;
                       }

                       // Update BarcodeID for the customer with CustomerID = idd
                       SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &hstmt);
                       String^ updateQuery = "UPDATE Customers SET BarcodeID = ? WHERE CustomerID = ?";
                       SQLWCHAR* sqlUpdateQuery = (SQLWCHAR*)(void*)Marshal::StringToHGlobalUni(updateQuery).ToPointer();

                       SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &barcodeID, 0, nullptr);
                       SQLBindParameter(hstmt, 2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &idd, 0, nullptr);

                       retcode = SQLExecDirect(hstmt, sqlUpdateQuery, SQL_NTS);

                       if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
                           // Update successful, proceed with UI updates
                           button11->Tag = idInput; // Store the alphanumeric QRCode in button11's Tag
                           pn_homepage->Controls->Clear();
                           pn_homepage->Controls->Add(scan_id);
                           scan_id->BringToFront();
                           scan_id->Show();
                           pn_homepage->Show();
                           pn_navbar->Show();
                           Marshal::FreeHGlobal(IntPtr(sqlUpdateQuery));
                           SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
                           SQLDisconnect(hdbc);
                           SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
                           SQLFreeHandle(SQL_HANDLE_ENV, henv);
                           break;
                       }
                       else {
                           SQLGetDiagRec(SQL_HANDLE_STMT, hstmt, 1, sqlState, &nativeError, errorMsg, sizeof(errorMsg), nullptr);
                           String^ errorDetails = gcnew String(errorMsg);
                           MessageBox::Show("Failed to update BarcodeID for CustomerID " + idd.ToString() + ". Error: " + errorDetails, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                           Marshal::FreeHGlobal(IntPtr(sqlUpdateQuery));
                           SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
                           SQLDisconnect(hdbc);
                           SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
                           SQLFreeHandle(SQL_HANDLE_ENV, henv);
                           continue;
                       }
                   }
                   else {
                       MessageBox::Show("Invalid ID. Please try again.", "Validation Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                       SQLDisconnect(hdbc);
                   }

                   SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, henv);
               }
               else {
                   SQLGetDiagRec(SQL_HANDLE_DBC, hdbc, 1, sqlState, &nativeError, errorMsg, sizeof(errorMsg), nullptr);
                   String^ errorDetails = gcnew String(errorMsg);
                   MessageBox::Show("Failed to connect to database. Error: " + errorDetails, "Connection Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, henv);
               }
           } while (true);
       }




private: System::Void button11_Click(System::Object^ sender, System::EventArgs^ e) {
    Button^ btn = safe_cast<Button^>(sender);
    String^ id = safe_cast<String^>(btn->Tag);

    if (String::IsNullOrEmpty(id)) {
        MessageBox::Show("No valid ID provided. Please scan ID first.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
    SQLHENV henv;
    SQLHDBC hdbc;
    SQLHSTMT hstmt;
    SQLRETURN retcode;

    SQLWCHAR trainNumBuffer[50];

    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv);
    SQLSetEnvAttr(henv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, henv, &hdbc);

    retcode = SQLDriverConnect(hdbc, nullptr, connStr, SQL_NTS, nullptr, 0, nullptr, SQL_DRIVER_NOPROMPT);

    if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
        SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &hstmt);

        String^ query = "SELECT TrainNum FROM Barcode WHERE QRCode = ?";
        SQLWCHAR* sqlQuery = (SQLWCHAR*)(void*)Marshal::StringToHGlobalUni(query).ToPointer();

        IntPtr idPtr = Marshal::StringToHGlobalUni(id);
        SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, id->Length, 0,
            (SQLPOINTER)idPtr.ToPointer(), 0, nullptr);

        retcode = SQLExecDirect(hstmt, sqlQuery, SQL_NTS);

        if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
            if (SQLFetch(hstmt) == SQL_SUCCESS) {
                SQLGetData(hstmt, 1, SQL_C_WCHAR, trainNumBuffer, sizeof(trainNumBuffer), nullptr);
                currentTrainNum = gcnew String(trainNumBuffer);

                // Clear panel and show chat room interface
                pn_homepage->Controls->Clear();

                // Create chat room panel
                Panel^ chatRoomPanel = gcnew Panel();
                chatRoomPanel->Size = pn_homepage->Size;
                chatRoomPanel->BackColor = System::Drawing::Color::Black; // Match the background color of the form

                // Calculate center positions
                int panelWidth = 500; // Width as previously set
                int panelHeight = 350; // Height as previously set
                int centerX = (pn_homepage->Width - panelWidth) / 2; // Center horizontally
                int centerY = (pn_homepage->Height - panelHeight) / 2; // Center vertically

                // Add chat room title
                Label^ chatTitle = gcnew Label();
                chatTitle->Text = "Chat for Train " + currentTrainNum;
                chatTitle->AutoSize = true;
                chatTitle->Font = gcnew System::Drawing::Font("Arial", 16, System::Drawing::FontStyle::Bold); // Increased from 14 to 16
                chatTitle->ForeColor = System::Drawing::Color::White; // Match the text color with the navbar
                chatTitle->Location = Point(centerX + (panelWidth - chatTitle->PreferredWidth) / 2, centerY); // Center the title

                // Add chat messages display
                chatDisplay = gcnew TextBox();
                chatDisplay->Multiline = true;
                chatDisplay->ReadOnly = true;
                chatDisplay->ScrollBars = ScrollBars::Vertical;
                chatDisplay->Size = System::Drawing::Size(panelWidth - 20, 200); // Width: 480 (500 - 20 for padding)
                chatDisplay->Location = Point(centerX + 10, centerY + 40); // Below the title with padding
                chatDisplay->BackColor = System::Drawing::Color::FromArgb(30, 30, 30); // Dark gray background for dark theme
                chatDisplay->ForeColor = System::Drawing::Color::White; // White text for contrast
                chatDisplay->Font = gcnew System::Drawing::Font("Arial", 12); // Increased from 10 to 12
                chatDisplay->BorderStyle = BorderStyle::FixedSingle; // Keep the border for clarity

                // Create message input
                messageInput = gcnew TextBox();
                messageInput->Size = System::Drawing::Size(panelWidth - 120, 30); // Width: 380 (500 - 120)
                messageInput->Location = Point(centerX + 10, centerY + 250); // Below the chat display
                messageInput->Font = gcnew System::Drawing::Font("Arial", 12); // Increased from 10 to 12
                messageInput->BackColor = System::Drawing::Color::FromArgb(30, 30, 30); // Dark theme for message input
                messageInput->ForeColor = System::Drawing::Color::White; // White text for contrast

                // Send button
                Button^ sendBtn = gcnew Button();
                sendBtn->Text = "Send";
                sendBtn->Size = System::Drawing::Size(80, 30);
                sendBtn->Location = Point(centerX + panelWidth - 100, centerY + 250); // Position to the right of the message input
                sendBtn->BackColor = System::Drawing::Color::Black;
                sendBtn->ForeColor = System::Drawing::Color::White;
                sendBtn->Font = gcnew System::Drawing::Font("Arial", 12); // Increased from 10 to 12
                sendBtn->Click += gcnew System::EventHandler(this, &customerDashboard::sendBtn_Click);

                // Add controls to the panel
                chatRoomPanel->Controls->Add(chatTitle);
                chatRoomPanel->Controls->Add(chatDisplay);
                chatRoomPanel->Controls->Add(messageInput);
                chatRoomPanel->Controls->Add(sendBtn);

                // Add the chat room panel to the homepage and show
                pn_homepage->Controls->Add(chatRoomPanel);
                pn_homepage->Show();
                pn_navbar->Show();

                // Load initial messages (assuming this is already implemented as in the previous response)
                LoadChatMessages();
            }
            else {
                MessageBox::Show("Train number not found.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
        else {
            MessageBox::Show("Failed to query train number.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }

        Marshal::FreeHGlobal(idPtr);
        Marshal::FreeHGlobal(IntPtr(sqlQuery));
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
        SQLDisconnect(hdbc);
    }
    else {
        MessageBox::Show("Database connection failed.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
    SQLFreeHandle(SQL_HANDLE_ENV, henv);
}



private: System::Void sendBtn_Click(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(messageInput->Text)) {
        MessageBox::Show("Message cannot be empty.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }

    String^ message = messageInput->Text;
    String^ trainNumStr = currentTrainNum;

    SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
    SQLHENV henv;
    SQLHDBC hdbc;
    SQLHSTMT hstmt;
    SQLRETURN retcode;

    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv);
    SQLSetEnvAttr(henv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, henv, &hdbc);

    retcode = SQLDriverConnect(hdbc, nullptr, connStr, SQL_NTS, nullptr, 0, nullptr, SQL_DRIVER_NOPROMPT);

    if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
        SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &hstmt);

        String^ insertQuery = "INSERT INTO Chat (Message, TrainNum) VALUES (?, ?)";
        SQLWCHAR* insertSql = (SQLWCHAR*)(void*)Marshal::StringToHGlobalUni(insertQuery).ToPointer();

        IntPtr msgPtr = Marshal::StringToHGlobalUni(message);
        IntPtr trainPtr = Marshal::StringToHGlobalUni(trainNumStr);

        SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, message->Length, 0,
            (SQLPOINTER)msgPtr.ToPointer(), 0, nullptr);
        SQLBindParameter(hstmt, 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, trainNumStr->Length, 0,
            (SQLPOINTER)trainPtr.ToPointer(), 0, nullptr);

        retcode = SQLExecDirect(hstmt, insertSql, SQL_NTS);

        if (retcode == SQL_SUCCESS || retcode == SQL_SUCCESS_WITH_INFO) {
            MessageBox::Show("Message sent successfully!", "Success");
            messageInput->Clear();
            LoadChatMessages(); // Refresh chat display
        }
        else {
            MessageBox::Show("Failed to send message.", "Error");
        }

        Marshal::FreeHGlobal(msgPtr);
        Marshal::FreeHGlobal(trainPtr);
        Marshal::FreeHGlobal(IntPtr(insertSql));
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
        SQLDisconnect(hdbc);
    }
    else {
        MessageBox::Show("Database connection failed.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
    SQLFreeHandle(SQL_HANDLE_ENV, henv);
}



        System::Void button8_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(home);
            home->BringToFront();
            home->Show();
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





		// Function for showing favorites
        System::Void button4_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(favourites);
            favourites->BringToFront();
            favourites->Show();
            pn_homepage->Show();
            pn_navbar->Show();

            // Initialize ODBC Environment
            SQLHENV env;
            SQLHDBC dbc;
            SQLHSTMT stmt;
            SQLRETURN ret;

            SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
            SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
            SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);

            // Connection String
            SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
            ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);

            if (SQL_SUCCEEDED(ret)) {
                // Allocate Statement Handle
                ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
                if (!SQL_SUCCEEDED(ret)) {
                    MessageBox::Show("Failed to allocate statement handle", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    SQLDisconnect(dbc);
                    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                    SQLFreeHandle(SQL_HANDLE_ENV, env);
                    return;
                }

                // Prepare SQL Query (Order by FavID DESC to get latest first)
                SQLWCHAR query[] = L"SELECT FavID, TrainNum FROM Favorites WHERE CustomerID = ? ORDER BY FavID DESC";
                SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &idd, 0, NULL);

                ret = SQLExecDirect(stmt, query, SQL_NTS);
                if (!SQL_SUCCEEDED(ret)) {
                    MessageBox::Show("Query execution failed", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    SQLDisconnect(dbc);
                    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                    SQLFreeHandle(SQL_HANDLE_ENV, env);
                    return;
                }

                // Create a stack to store favorite trains       button13_Click
                TrainStack trainStack;

                // Read query results and push to stack
                SQLINTEGER favId, trainNum;
                SQLLEN len;

                while (SQLFetch(stmt) == SQL_SUCCESS) {
                    SQLGetData(stmt, 1, SQL_C_LONG, &favId, 0, &len);
                    SQLGetData(stmt, 2, SQL_C_LONG, &trainNum, 0, &len);
                    trainStack.push(favId, trainNum);
                }

                // Create a DataTable to store the results
                System::Data::DataTable^ dataTable = gcnew System::Data::DataTable();
                dataTable->Columns->Add(" ", int::typeid);
                dataTable->Columns->Add("Train", System::String::typeid);

                // Fill DataTable from stack
                trainStack.fillDataTable(dataTable);

                // Bind to dataGridView2
                dataGridView2->DataSource = dataTable;
                dataGridView2->ReadOnly = true;
                dataGridView2->AllowUserToAddRows = false;
                dataGridView2->AllowUserToDeleteRows = false;
                dataGridView2->AllowUserToOrderColumns = false;
                dataGridView2->AllowUserToResizeColumns = false;
                dataGridView2->AllowUserToResizeRows = false;

                // Clean up
                SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            }
            else {
                MessageBox::Show("Database Connection Failed!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }

            // Disconnect and Free Handles
            SQLDisconnect(dbc);
            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
            SQLFreeHandle(SQL_HANDLE_ENV, env);
        }



/*


        // Convert std::wstring to System::String^
        System::String^ StdWstringToSystemString(const std::wstring& wstr) {
            return gcnew System::String(wstr.c_str());
        }

        // Function to fetch notifications and populate listView1
        void FetchAndDisplayNotifications() {
            SQLHENV env = SQL_NULL_HENV;
            SQLHDBC dbc = SQL_NULL_HDBC;
            SQLHSTMT stmt = SQL_NULL_HSTMT;
            SQLRETURN ret;

            // Connection string
            SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";

            // Variables for fetched data
            SQLINTEGER priorityValue;
            SQLWCHAR messageBuffer[501];
            SQLLEN lenPriority, lenMessage;

            NotificationStack notificationStack;
            std::vector<Notification> tempNotifications;

            try {
                // Allocate environment handle
                ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
                if (!SQL_SUCCEEDED(ret)) throw gcnew System::Exception("Failed to allocate environment handle.");

                // Set ODBC version
                ret = SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
                if (!SQL_SUCCEEDED(ret)) throw gcnew System::Exception("Failed to set ODBC version.");

                // Allocate connection handle
                ret = SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);
                if (!SQL_SUCCEEDED(ret)) throw gcnew System::Exception("Failed to allocate connection handle.");

                // Connect to database
                ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);
                if (!SQL_SUCCEEDED(ret)) {
                    SQLWCHAR sqlState[6] = { 0 };
                    SQLWCHAR errorMsg[SQL_MAX_MESSAGE_LENGTH] = { 0 };
                    SQLSMALLINT textLength = 0;
                    SQLINTEGER nativeError = 0;
                    SQLGetDiagRec(SQL_HANDLE_DBC, dbc, 1, sqlState, &nativeError, errorMsg, SQL_MAX_MESSAGE_LENGTH, &textLength);
                    throw gcnew System::Exception(gcnew System::String(errorMsg));
                }

                // Allocate statement handle
                ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
                if (!SQL_SUCCEEDED(ret)) throw gcnew System::Exception("Failed to allocate statement handle.");

                // Execute query
                std::wstring query = L"SELECT Priority, Message FROM Notifications ORDER BY DateCreated DESC";
                ret = SQLExecDirect(stmt, (SQLWCHAR*)query.c_str(), SQL_NTS);
                if (!SQL_SUCCEEDED(ret)) {
                    SQLWCHAR sqlState[6] = { 0 };
                    SQLWCHAR errorMsg[SQL_MAX_MESSAGE_LENGTH] = { 0 };
                    SQLSMALLINT textLength = 0;
                    SQLINTEGER nativeError = 0;
                    SQLGetDiagRec(SQL_HANDLE_STMT, stmt, 1, sqlState, &nativeError, errorMsg, SQL_MAX_MESSAGE_LENGTH, &textLength);
                    throw gcnew System::Exception(gcnew System::String(errorMsg));
                }

                // Fetch notifications
                while (SQL_SUCCEEDED(SQLFetch(stmt))) {
                    // Get Priority
                    ret = SQLGetData(stmt, 1, SQL_C_SLONG, &priorityValue, 0, &lenPriority);
                    if (!SQL_SUCCEEDED(ret)) priorityValue = 0;

                    // Get Message
                    ret = SQLGetData(stmt, 2, SQL_C_WCHAR, messageBuffer, sizeof(messageBuffer), &lenMessage);
                    if (!SQL_SUCCEEDED(ret) || lenMessage == SQL_NULL_DATA) {
                        messageBuffer[0] = L'\0';
                    }
                    else {
                        messageBuffer[(sizeof(messageBuffer) / sizeof(SQLWCHAR)) - 1] = L'\0';
                    }

                    // Store in vector
                    tempNotifications.emplace_back(messageBuffer, priorityValue);
                }

                // Sort notifications by priority (ascending)
                std::sort(tempNotifications.begin(), tempNotifications.end(), compareNotificationsByPriority);

                // Push to stack
                for (const auto& notification : tempNotifications) {
                    notificationStack.push(notification);
                }

                // Clear listView1
                listView1->Items->Clear();

                // Populate listView1 (highest priority first)
                while (!notificationStack.isEmpty()) {
                    const Notification& notif = notificationStack.top();
                    System::Windows::Forms::ListViewItem^ item = gcnew System::Windows::Forms::ListViewItem();

                    // Set priority text
                    System::String^ priorityStr;
                    switch (notif.priority) {
                    case 3:
                        priorityStr = "High";
                        item->ForeColor = System::Drawing::Color::Red;
                        break;
                    case 2:
                        priorityStr = "Normal";
                        item->ForeColor = System::Drawing::Color::Blue;
                        break;
                    case 1:
                        priorityStr = "Low";
                        item->ForeColor = System::Drawing::Color::Green;
                        break;
                    default:
                        priorityStr = "Unknown";
                        item->ForeColor = System::Drawing::Color::Black;
                        break;
                    }

                    item->Text = priorityStr;
                    item->SubItems->Add(StdWstringToSystemString(notif.message));
                    listView1->Items->Add(item);
                    notificationStack.pop();
                }

                if (listView1->Items->Count == 0) {
                    listView1->Items->Add("No notifications found.");
                }
            }
            catch (System::Exception^ ex) {
                MessageBox::Show("Error fetching notifications: " + ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally {
                // Cleanup
                if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                if (dbc != SQL_NULL_HDBC) SQLDisconnect(dbc);
                if (dbc != SQL_NULL_HDBC) SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                if (env != SQL_NULL_HENV) SQLFreeHandle(SQL_HANDLE_ENV, env);
            }
        }

    private: System::Void button5_Click(System::Object^ sender, System::EventArgs^ e) {
        pn_homepage->Controls->Clear();
        pn_homepage->Controls->Add(notifications);
        notifications->BringToFront();
        notifications->Show();
        pn_homepage->Show();
        pn_navbar->Show();
        FetchAndDisplayNotifications();
    }

*/












// Button click event handler
 // Button click event handler
System::Void button5_Click(System::Object^ sender, System::EventArgs^ e) {
    pn_homepage->Controls->Clear();
    pn_homepage->Controls->Add(notifications);
    notifications->BringToFront();
    notifications->Show();
    pn_homepage->Show();
    pn_navbar->Show();

    // Fetch and display notifications in ListBox11
    FetchAndDisplayNotifications();
}

// Custom draw for ListBox items
System::Void ListBox11_DrawItem(System::Object^ sender, DrawItemEventArgs^ e) {
    if (e->Index < 0) return;

    // Get the item (stored as a tuple of text and priority)
    auto item = safe_cast<Tuple<String^, int>^>(ListBox11->Items[e->Index]);

    // Draw background
    e->DrawBackground();

    // Choose color based on priority
    System::Drawing::Brush^ textBrush;
    int priority = item->Item2;
    switch (priority) {
    case 3: // High
        textBrush = gcnew SolidBrush(Color::Red);
        break;
    case 2: // Normal
        textBrush = gcnew SolidBrush(Color::Yellow);
        break;
    case 1: // Low
        textBrush = gcnew SolidBrush(Color::Green);
        break;
    default:
        textBrush = gcnew SolidBrush(Color::Black);
        break;
    }

    // Draw the text
    e->Graphics->DrawString(item->Item1, e->Font, textBrush, e->Bounds);

    // Draw focus rectangle if needed
    e->DrawFocusRectangle();

    // Clean up
    delete textBrush;
}

// Fetch notifications and display in ListBox11
void FetchAndDisplayNotifications() {
    SQLHENV env = SQL_NULL_HENV;
    SQLHDBC dbc = SQL_NULL_HDBC;
    SQLHSTMT stmt = SQL_NULL_HSTMT;
    SQLRETURN ret;

    // Connection string
    SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";

    // Variables for fetched data
    SQLINTEGER priorityValue;
    SQLWCHAR messageBuffer[501];
    SQLLEN lenPriority, lenMessage;

    NotificationStack notificationStack;
    std::vector<Notification> tempNotifications;

    try {
        // Allocate environment handle
        ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
        if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Failed to allocate environment handle.");

        // Set ODBC version
        ret = SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
        if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Failed to set ODBC version.");

        // Allocate connection handle
        ret = SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);
        if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Failed to allocate connection handle.");

        // Connect to database
        SQLWCHAR retConnStr[1024];
        SQLSMALLINT retConnStrLen;
        ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, retConnStr, 1024, &retConnStrLen, SQL_DRIVER_NOPROMPT);
        if (!SQL_SUCCEEDED(ret)) {
            SQLWCHAR sqlState[6] = { 0 };
            SQLINTEGER nativeError = 0;
            SQLWCHAR errorMsg[SQL_MAX_MESSAGE_LENGTH] = { 0 };
            SQLSMALLINT textLength = 0;
            SQLGetDiagRec(SQL_HANDLE_DBC, dbc, 1, sqlState, &nativeError, errorMsg, SQL_MAX_MESSAGE_LENGTH, &textLength);
            throw gcnew Exception(msclr::interop::marshal_as<String^>(std::wstring(errorMsg)));
        }

        // Allocate statement handle
        ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
        if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Failed to allocate statement handle.");

        // Execute query
        std::wstring query = L"SELECT Priority, Message FROM Notifications ORDER BY DateCreated DESC";
        ret = SQLExecDirect(stmt, (SQLWCHAR*)query.c_str(), SQL_NTS);
        if (!SQL_SUCCEEDED(ret)) {
            SQLWCHAR sqlState[6] = { 0 };
            SQLINTEGER nativeError = 0;
            SQLWCHAR errorMsg[SQL_MAX_MESSAGE_LENGTH] = { 0 };
            SQLSMALLINT textLength = 0;
            SQLGetDiagRec(SQL_HANDLE_STMT, stmt, 1, sqlState, &nativeError, errorMsg, SQL_MAX_MESSAGE_LENGTH, &textLength);
            throw gcnew Exception(msclr::interop::marshal_as<String^>(std::wstring(errorMsg)));
        }

        // Fetch data
        while (SQL_SUCCEEDED(SQLFetch(stmt))) {
            // Get Priority
            ret = SQLGetData(stmt, 1, SQL_C_SLONG, &priorityValue, 0, &lenPriority);
            if (!SQL_SUCCEEDED(ret)) priorityValue = 0;

            // Get Message
            ret = SQLGetData(stmt, 2, SQL_C_WCHAR, messageBuffer, sizeof(messageBuffer), &lenMessage);
            if (!SQL_SUCCEEDED(ret) || lenMessage == SQL_NULL_DATA) {
                messageBuffer[0] = L'\0';
            }
            else {
                messageBuffer[(sizeof(messageBuffer) / sizeof(SQLWCHAR)) - 1] = L'\0';
            }

            // Store in vector
            tempNotifications.emplace_back(messageBuffer, priorityValue);
        }

        // Sort notifications
        std::sort(tempNotifications.begin(), tempNotifications.end(), compareNotificationsByPriority);

        // Push to stack
        for (const auto& notification : tempNotifications) {
            notificationStack.push(notification);
        }

        // Clear ListBox
        ListBox11->Items->Clear();

        // Add to ListBox (highest priority first)
        while (!notificationStack.isEmpty()) {
            const Notification& notif = notificationStack.top();
            String^ displayText = msclr::interop::marshal_as<String^>(notif.toString());
            ListBox11->Items->Add(gcnew Tuple<String^, int>(displayText, notif.priority));
            notificationStack.pop();
        }
    }
    catch (Exception^ ex) {
        MessageBox::Show("Error fetching notifications: " + ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
    catch (const std::exception& ex) {
        MessageBox::Show(msclr::interop::marshal_as<String^>(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
    finally {
        // Cleanup
        if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        if (dbc != SQL_NULL_HDBC) SQLDisconnect(dbc);
        if (dbc != SQL_NULL_HDBC) SQLFreeHandle(SQL_HANDLE_DBC, dbc);
        if (env != SQL_NULL_HENV) SQLFreeHandle(SQL_HANDLE_ENV, env);
    }
}













        System::Void button6_Click(System::Object^ sender, System::EventArgs^ e) {
            pn_homepage->Controls->Clear();
            pn_homepage->Controls->Add(complaints);
            complaints->BringToFront();
            complaints->Show();
            pn_homepage->Show();
            pn_navbar->Show();
        }

        System::Void button7_Click(System::Object^ sender, System::EventArgs^ e) {
          //Exit program and load login page
			Application::Exit();
			System::Windows::Forms::Application::Restart();
			

        }
        //qrcode

        System::Void comboBox1_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
        }

        System::Void to_cb_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
        }
        
       
        
          void show_btn_Click(System::Object^ sender, System::EventArgs^ e) {
            // Get values from ComboBoxes
            String^ fromStation = from_cb->Text;
            String^ toStation = to_cb->Text;
            // Check if both ComboBoxes have values
            if (String::IsNullOrEmpty(fromStation) || String::IsNullOrEmpty(toStation)) {
                MessageBox::Show("Please select both starting and destination stations.");
                return;
            }
            // Check if fromStation and toStation are the same
            if (fromStation == toStation) {
                MessageBox::Show("The starting and destination stations cannot be the same.");
                return;
            }
            // Convert managed String^ to std::wstring
            std::wstring fromW = marshal_as<std::wstring>(fromStation);
            std::wstring toW = marshal_as<std::wstring>(toStation);
            // Compose the query with user input
            std::wstring query =
                L"SELECT DISTINCT t1.TrainNum "
                L"FROM Trains t1 "
                L"JOIN Trains t2 ON t1.TrainNum = t2.TrainNum "
                L"WHERE t1.Station = '" + fromW + L"' "
                L"AND t2.Station = '" + toW + L"' "
                L"AND t1.Done < t2.Done "
                L"ORDER BY t1.TrainNum;";
            // Setup ODBC
            SQLHENV hEnv;
            SQLHDBC hDbc;
            SQLHSTMT hStmt;
            SQLRETURN ret;
            SQLWCHAR connStr[] = L"DRIVER={ODBC Driver 17 for SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
            // Allocate environment handle
            SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
            SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
            // Allocate connection handle
            SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);
            ret = SQLDriverConnect(hDbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_COMPLETE);
            if (SQL_SUCCEEDED(ret))
            {
                // Allocate statement handle
                SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
                // Execute query
                ret = SQLExecDirect(hStmt, (SQLWCHAR*)query.c_str(), SQL_NTS);
                if (SQL_SUCCEEDED(ret))
                {
                    // Create DataTable to bind to DataGridView
                    DataTable^ table = gcnew DataTable();
                    table->Columns->Add("TrainNum", String::typeid);
                    SQLWCHAR trainNum[100];
                    bool hasResults = false;
                    while (SQLFetch(hStmt) == SQL_SUCCESS)
                    {
                        SQLGetData(hStmt, 1, SQL_C_WCHAR, trainNum, sizeof(trainNum), NULL);
                        table->Rows->Add(gcnew String(trainNum));
                        hasResults = true;
                    }
                    if (hasResults) {
                        this->dataGridView1->Columns->Clear();
                        this->dataGridView1->DataSource = table;
                        ////////////////////////////////////////////////////////////////////////////////////////////
                        DataGridViewButtonColumn^ buttonColumn = gcnew DataGridViewButtonColumn();
                        buttonColumn->HeaderText = "Favorite";
						// add photo insted of text
                        buttonColumn->Text = "Favorite";
                        buttonColumn->UseColumnTextForButtonValue = true;
                        this->dataGridView1->Columns->Add(buttonColumn);
                        // Set column width or any other properties
						this->dataGridView1->Columns["TrainNum"]->Width = 250;
						this->dataGridView1->Columns["TrainNum"]->HeaderText = "Train Number";
						this->dataGridView1->Columns["TrainNum"]->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
						this->dataGridView1->Columns["TrainNum"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
						// Set the DataGridView properties
						this->dataGridView1->AutoSizeRowsMode = DataGridViewAutoSizeRowsMode::AllCells;
                        //// add button to location
                        //DataGridViewButtonColumn^ buttonColumn2 = gcnew DataGridViewButtonColumn();
                        //buttonColumn2->HeaderText = "Location";
                        //// add photo insted of text
                        //buttonColumn2->Text = "Location";
                        //buttonColumn2->UseColumnTextForButtonValue = true;
                        //this->dataGridView1->Columns->Add(buttonColumn2);
                        //// Set column width or any other properties
                        //this->dataGridView1->Columns["TrainNum"]->Width = 500;
                        //this->dataGridView1->Columns["TrainNum"]->HeaderText = "Train Number";
                        //this->dataGridView1->Columns["TrainNum"]->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
                        //this->dataGridView1->Columns["TrainNum"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
                        // Set the DataGridView properties
                        this->dataGridView1->AutoSizeRowsMode = DataGridViewAutoSizeRowsMode::AllCells;
                        if (this->dataGridView1->Columns->Contains("TrainNum"))
                        {
                            this->dataGridView1->Columns["TrainNum"]->Width = 250;
                        }
                    }
                    else {
                        MessageBox::Show("No trains found for the selected route.");
                    }
                }
                else
                {
                    MessageBox::Show("Query execution failed.");
                }
                SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
                SQLDisconnect(hDbc);
            }
            else
            {
                MessageBox::Show("Database connection failed.");
            }
            SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
            SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        }

    



        //connection to database


		//function to add to favorites from the datagridview
        void dataGridView1_CellContentClick(System::Object^ sender, DataGridViewCellEventArgs^ e) {
            // Initialize ODBC Environment
            SQLHENV env;
            SQLHDBC dbc;
            SQLRETURN ret;

            SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
            SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
            SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);

            // Connection String
            SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
            ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);
            if (e->RowIndex >= 0 && this->dataGridView1->Columns[e->ColumnIndex]->HeaderText == "Favorite") {
                String^ trainNum = this->dataGridView1->Rows[e->RowIndex]->Cells["TrainNum"]->Value->ToString();

                SQLHSTMT stmt = nullptr;
                SQLRETURN ret;
                SQLLEN len;
                int exists = 0;
                int customerID = static_cast<int>(idd); // assuming idd is declared and defined globally
                pin_ptr<const wchar_t> wTrainNum = PtrToStringChars(trainNum);

                //////////////////////////////////////////////////////////////////////////////////////////////////////////////
                if (dbc == nullptr) {
                    MessageBox::Show("Database connection is null!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return;
                }
                //////////////////////////////////////////////////////////////////////////////////////////////////////////////




                // 1. Check if this train is already in favorites
                SQLWCHAR checkQuery[] = L"SELECT COUNT(*) FROM Favorites WHERE TrainNum = ? AND CustomerID = ?;";
                ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
                if (!SQL_SUCCEEDED(ret)) {
                    MessageBox::Show("Failed to allocate statement handle.");
                    return;
                }
                SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 100, 0, (SQLPOINTER)wTrainNum, 0, NULL);
                SQLBindParameter(stmt, 2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &customerID, 0, NULL);
                ret = SQLExecDirect(stmt, checkQuery, SQL_NTS);
                if (SQL_SUCCEEDED(ret) && SQLFetch(stmt) == SQL_SUCCESS) {
                    SQLGetData(stmt, 1, SQL_C_LONG, &exists, 0, &len);
                    if (exists > 0) {
                        MessageBox::Show("Train is already in favorites.", "Info", MessageBoxButtons::OK, MessageBoxIcon::Information);
                        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                        return;
                    }
                }
                SQLFreeHandle(SQL_HANDLE_STMT, stmt);

                // 2. Insert into Favorites
                SQLWCHAR insertQuery[] = L"INSERT INTO Favorites (TrainNum, CustomerID) VALUES (?, ?);";
                ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
                if (!SQL_SUCCEEDED(ret)) {
                    MessageBox::Show("Failed to allocate statement handle.");
                    return;
                }
                SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 100, 0, (SQLPOINTER)wTrainNum, 0, NULL);
                SQLBindParameter(stmt, 2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &customerID, 0, NULL);
                ret = SQLExecDirect(stmt, insertQuery, SQL_NTS);
                if (SQL_SUCCEEDED(ret)) {
                    MessageBox::Show("Train added to favorites!", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                else {
                    MessageBox::Show("Failed to add train to favorites.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
                SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            }
        }


        
      

       
    private: System::Void dataGridView2_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
    }
private: System::Void dataGridView1_CellContentClick_1(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
}

private: System::Void button9_Click(System::Object^ sender, System::EventArgs^ e) {
    Process::Start("C:\\Users\\3mr\\Desktop\\visitedPlaner\\x64\\Debug\\visitedPlaner.exe");

                   //C:\Users\3mr\Desktop\visitedPlaner\x64\Debug
}


       void show_error(SQLHANDLE handle, SQLSMALLINT type)
       {
           SQLWCHAR sqlState[6], message[1024];
           SQLINTEGER nativeError;
           SQLSMALLINT length;
           SQLGetDiagRec(type, handle, 1, sqlState, &nativeError, message, sizeof(message) / sizeof(SQLWCHAR), &length);
           System::String^ errorMsg = gcnew System::String(message);
           System::Windows::Forms::MessageBox::Show(errorMsg, "Database Error",
               System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
       }

       // Rating function
       bool rateTrainByCustomer_FloatAvgStored(SQLHDBC dbc, double userRating, int idd)
       {
           SQLRETURN ret;
           SQLHSTMT stmtCustomer = SQL_NULL_HSTMT;
           SQLHSTMT stmtBarcode = SQL_NULL_HSTMT;
           SQLHSTMT stmtRateCheck = SQL_NULL_HSTMT;
           SQLHSTMT stmtRateUpdate = SQL_NULL_HSTMT;
           SQLHSTMT stmtRateInsert = SQL_NULL_HSTMT;

           // Initialize variables
           int customerBarcodeID = 0;
           SQLLEN barcodeIdLen = SQL_NULL_DATA;
           SQLWCHAR trainNumW[101] = { 0 };
           SQLLEN trainNumLen = 0;
           double newUserRating = userRating;
           double currentAverageRate = 0.0;
           int currentCustomerCount = 0;
           SQLLEN rateAvgLen = SQL_NULL_DATA;
           SQLLEN custCountLen = SQL_NULL_DATA;
           bool rateRecordExists = false;
           double newAverageRate = 0.0;
           int newCustomerCount = 0;

           // Step 0: Validate logged-in customer
           if (idd <= 0) {
               System::Windows::Forms::MessageBox::Show(
                   "No valid customer logged in (CustomerID = " + idd + "). Cannot proceed with rating.",
                   "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
               return false;
           }
           int customerID = idd;

           // Step 1: Start Transaction
           ret = SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, 0);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(dbc, SQL_HANDLE_DBC);
               System::Windows::Forms::MessageBox::Show("Failed to turn off auto-commit.",
                   "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
               return false;
           }

           // Step 2: Check if the customer has a BarcodeID
           ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmtCustomer);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(dbc, SQL_HANDLE_DBC);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           SQLWCHAR queryCustomer[] = L"SELECT BarcodeID FROM Customers WHERE CustomerID = ?";
           ret = SQLPrepare(stmtCustomer, queryCustomer, SQL_NTS);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(stmtCustomer, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           ret = SQLBindParameter(stmtCustomer, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &customerID, 0, NULL);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(stmtCustomer, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           ret = SQLExecute(stmtCustomer);
           if (SQL_SUCCEEDED(ret)) {
               ret = SQLBindCol(stmtCustomer, 1, SQL_C_SLONG, &customerBarcodeID, sizeof(customerBarcodeID), &barcodeIdLen);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtCustomer, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLFetch(stmtCustomer);
               if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
                   if (barcodeIdLen == SQL_NULL_DATA || customerBarcodeID <= 0) {
                       System::Windows::Forms::MessageBox::Show(
                           "You do not have a QR Code/Barcode assigned to your account.",
                           "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
                       SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
                       SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                       SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                       return false;
                   }
               }
               else if (ret == SQL_NO_DATA) {
                   System::Windows::Forms::MessageBox::Show(
                       "Customer record not found (ID: " + customerID + ").",
                       "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }
               else {
                   show_error(stmtCustomer, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }
           }
           else {
               show_error(stmtCustomer, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }
           SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);

           // Step 3: Get the TrainNum associated with the BarcodeID  connStr
           ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmtBarcode);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(dbc, SQL_HANDLE_DBC);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           SQLWCHAR queryBarcode[] = L"SELECT TrainNum FROM Barcode WHERE BarcodeID = ?";
           ret = SQLPrepare(stmtBarcode, queryBarcode, SQL_NTS);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(stmtBarcode, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           ret = SQLBindParameter(stmtBarcode, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &customerBarcodeID, 0, NULL);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(stmtBarcode, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           ret = SQLExecute(stmtBarcode);
           if (SQL_SUCCEEDED(ret)) {
               ret = SQLBindCol(stmtBarcode, 1, SQL_C_WCHAR, trainNumW, sizeof(trainNumW), &trainNumLen);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtBarcode, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLFetch(stmtBarcode);
               if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
                   if (trainNumLen == SQL_NULL_DATA || trainNumLen <= 0) {
                       System::Windows::Forms::MessageBox::Show(
                           "Barcode found, but it's not associated with a Train Number.",
                           "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
                       SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
                       SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                       SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                       return false;
                   }
                   if (trainNumLen >= sizeof(trainNumW)) {
                       trainNumLen = sizeof(trainNumW) - sizeof(SQLWCHAR);
                   }
                   trainNumW[trainNumLen / sizeof(SQLWCHAR)] = L'\0';
               }
               else if (ret == SQL_NO_DATA) {
                   System::Windows::Forms::MessageBox::Show(
                       "Barcode ID " + customerBarcodeID + " not found in Barcode table.",
                       "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }
               else {
                   show_error(stmtBarcode, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }
           }
           else {
               show_error(stmtBarcode, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }
           SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);

           // Step 4: Validate rating
           if (newUserRating < 1.0 || newUserRating > 5.0) {
               System::Windows::Forms::MessageBox::Show(
                   "Rating must be between 1 and 5.",
                   "Invalid Rating", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Warning);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           // Step 5: Get Existing Rate Info & Check Existence
           ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmtRateCheck);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(dbc, SQL_HANDLE_DBC);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           SQLWCHAR queryRateCheck[] = L"SELECT Ratee, sumofcustomers FROM Rate WHERE TrainNum = ?";
           ret = SQLPrepare(stmtRateCheck, queryRateCheck, SQL_NTS);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(stmtRateCheck, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtRateCheck);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           ret = SQLBindParameter(stmtRateCheck, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 100, 0, trainNumW, sizeof(trainNumW), &trainNumLen);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(stmtRateCheck, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtRateCheck);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           ret = SQLExecute(stmtRateCheck);
           if (SQL_SUCCEEDED(ret)) {
               ret = SQLBindCol(stmtRateCheck, 1, SQL_C_DOUBLE, &currentAverageRate, sizeof(currentAverageRate), &rateAvgLen);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateCheck, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateCheck);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLBindCol(stmtRateCheck, 2, SQL_C_SLONG, &currentCustomerCount, sizeof(currentCustomerCount), &custCountLen);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateCheck, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateCheck);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLFetch(stmtRateCheck);
               if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
                   rateRecordExists = true;
                   if (rateAvgLen == SQL_NULL_DATA) currentAverageRate = 0.0;
                   if (custCountLen == SQL_NULL_DATA) currentCustomerCount = 0;
               }
               else if (ret == SQL_NO_DATA) {
                   rateRecordExists = false;
                   currentAverageRate = 0.0;
                   currentCustomerCount = 0;
               }
               else {
                   show_error(stmtRateCheck, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateCheck);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }
           }
           else {
               show_error(stmtRateCheck, SQL_HANDLE_STMT);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtRateCheck);
               SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }
           SQLFreeHandle(SQL_HANDLE_STMT, stmtRateCheck);

           // Step 6: Calculate New Average Rate
           newCustomerCount = currentCustomerCount + 1;
           if (newCustomerCount > 0) {
               double previousSum = currentAverageRate * static_cast<double>(currentCustomerCount);
               double totalSum = previousSum + newUserRating;
               newAverageRate = totalSum / static_cast<double>(newCustomerCount);
           }
           else {
               newAverageRate = newUserRating;
           }

           // Step 7: Update or Insert Rate Record
           if (rateRecordExists) {
               ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmtRateUpdate);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(dbc, SQL_HANDLE_DBC);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               SQLWCHAR queryUpdate[] = L"UPDATE Rate SET Ratee = ?, sumofcustomers = ? WHERE TrainNum = ?";
               ret = SQLPrepare(stmtRateUpdate, queryUpdate, SQL_NTS);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateUpdate, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateUpdate);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLBindParameter(stmtRateUpdate, 1, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 15, 0, &newAverageRate, 0, NULL);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateUpdate, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateUpdate);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLBindParameter(stmtRateUpdate, 2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &newCustomerCount, 0, NULL);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateUpdate, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateUpdate);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLBindParameter(stmtRateUpdate, 3, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 100, 0, trainNumW, sizeof(trainNumW), &trainNumLen);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateUpdate, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateUpdate);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLExecute(stmtRateUpdate);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateUpdate, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateUpdate);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }
               SQLFreeHandle(SQL_HANDLE_STMT, stmtRateUpdate);
           }
           else {
               ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmtRateInsert);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(dbc, SQL_HANDLE_DBC);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               SQLWCHAR queryInsert[] = L"INSERT INTO Rate (TrainNum, Ratee, sumofcustomers) VALUES (?, ?, ?)";
               ret = SQLPrepare(stmtRateInsert, queryInsert, SQL_NTS);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateInsert, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateInsert);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLBindParameter(stmtRateInsert, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 100, 0, trainNumW, sizeof(trainNumW), &trainNumLen);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateInsert, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateInsert);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLBindParameter(stmtRateInsert, 2, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 15, 0, &newAverageRate, 0, NULL);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateInsert, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateInsert);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLBindParameter(stmtRateInsert, 3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &newCustomerCount, 0, NULL);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateInsert, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateInsert);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }

               ret = SQLExecute(stmtRateInsert);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtRateInsert, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtRateInsert);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   return false;
               }
               SQLFreeHandle(SQL_HANDLE_STMT, stmtRateInsert);
           }

           // Step 8: Commit Transaction
           ret = SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_COMMIT);
           if (!SQL_SUCCEEDED(ret)) {
               show_error(dbc, SQL_HANDLE_DBC);
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
               return false;
           }

           // Step 9: Restore Auto-commit
           SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
           return true;
       }

       // Button click event handler
      private: System::Void button10_Click(System::Object^ sender, System::EventArgs^ e)
      {
          // Create a dynamic dialog form for rating input
          System::Windows::Forms::Form^ ratingDialog = gcnew System::Windows::Forms::Form();
          System::Windows::Forms::Label^ labelPrompt = gcnew System::Windows::Forms::Label();
          System::Windows::Forms::TextBox^ textBoxRating = gcnew System::Windows::Forms::TextBox();
          System::Windows::Forms::Button^ buttonOK = gcnew System::Windows::Forms::Button();
          System::Windows::Forms::Button^ buttonCancel = gcnew System::Windows::Forms::Button();

          // Configure the dialog form
          ratingDialog->Text = "Rate the Train";
          ratingDialog->Size = System::Drawing::Size(220, 150);
          ratingDialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
          ratingDialog->MaximizeBox = false;
          ratingDialog->MinimizeBox = false;
          ratingDialog->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;

          // Configure the label
          labelPrompt->AutoSize = true;
          labelPrompt->Location = System::Drawing::Point(20, 20);
          labelPrompt->Text = "Enter rating (1-5) for the train:";

          // Configure the TextBox
          textBoxRating->Location = System::Drawing::Point(20, 50);
          textBoxRating->Size = System::Drawing::Size(100, 20);
          textBoxRating->Name = "textBoxRating";

          // Configure the OK button
          buttonOK->Text = "OK";
          buttonOK->Location = System::Drawing::Point(20, 80);
          buttonOK->Size = System::Drawing::Size(75, 25);
          buttonOK->DialogResult = System::Windows::Forms::DialogResult::OK;

          // Configure the Cancel button
          buttonCancel->Text = "Cancel";
          buttonCancel->Location = System::Drawing::Point(100, 80);
          buttonCancel->Size = System::Drawing::Size(75, 25);
          buttonCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;

          // Add controls to the dialog
          ratingDialog->Controls->Add(labelPrompt);
          ratingDialog->Controls->Add(textBoxRating);
          ratingDialog->Controls->Add(buttonOK);
          ratingDialog->Controls->Add(buttonCancel);

          // Set Accept and Cancel buttons
          ratingDialog->AcceptButton = buttonOK;
          ratingDialog->CancelButton = buttonCancel;

          // Show the dialog and collect the rating
          if (ratingDialog->ShowDialog() != System::Windows::Forms::DialogResult::OK)
          {
              // User canceled the dialog
              return;
          }

          // Validate rating input from the dialog
          double rating;
          if (!System::Double::TryParse(textBoxRating->Text, rating) || rating < 1.0 || rating > 5.0)
          {
              System::Windows::Forms::MessageBox::Show(
                  "Please enter a valid rating between 1 and 5.",
                  "Invalid Input", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Warning);
              return;
          }

          // Database connection setup
          SQLHENV henv = SQL_NULL_HENV;
          SQLHDBC dbc = SQL_NULL_HDBC;
          SQLRETURN ret;

          // Allocate environment handle
          ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv);
          if (!SQL_SUCCEEDED(ret))
          {
              System::Windows::Forms::MessageBox::Show(
                  "Failed to allocate environment handle.",
                  "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
              return;
          }

          // Set ODBC version
          ret = SQLSetEnvAttr(henv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
          if (!SQL_SUCCEEDED(ret))
          {
              System::Windows::Forms::MessageBox::Show(
                  "Failed to set ODBC version.",
                  "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
              SQLFreeHandle(SQL_HANDLE_ENV, henv);
              return;
          }

          // Allocate connection handle
          ret = SQLAllocHandle(SQL_HANDLE_DBC, henv, &dbc);
          if (!SQL_SUCCEEDED(ret))
          {
              System::Windows::Forms::MessageBox::Show(
                  "Failed to allocate connection handle.",
                  "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
              SQLFreeHandle(SQL_HANDLE_ENV, henv);
              return;
          }

          // Connect to the database (update with your DSN or DSN-less connection string)
          SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
          // Example DSN-less for SQL Server: L"Driver={ODBC Driver 17 for SQL Server};Server=localhost;Database=TrainDatabase;UID=sa;PWD=your_password;";
          ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);
          if (!SQL_SUCCEEDED(ret))
          {
              show_error(dbc, SQL_HANDLE_DBC);
              SQLFreeHandle(SQL_HANDLE_DBC, dbc);
              SQLFreeHandle(SQL_HANDLE_ENV, henv);
              System::Windows::Forms::MessageBox::Show(
                  "Failed to connect to the database.",
                  "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
              return;
          }

          // Check if a valid customer is logged in
          if (idd <= 0)
          {
              System::Windows::Forms::MessageBox::Show(
                  "No valid customer is logged in. Please log in to rate a train.",
                  "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
              SQLDisconnect(dbc);
              SQLFreeHandle(SQL_HANDLE_DBC, dbc);
              SQLFreeHandle(SQL_HANDLE_ENV, henv);
              return;
          }

          // Call the rating function
          bool result = rateTrainByCustomer_FloatAvgStored(dbc, rating, idd);

          // Provide feedback
          if (result)
          {
              System::Windows::Forms::MessageBox::Show(
                  "Thank you! Your rating has been submitted successfully!",
                  "Success", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Information);
          }
          else
          {
              System::Windows::Forms::MessageBox::Show(
                  "Failed to submit train rating. Please try again or check the error logs.",
                  "Error", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
          }

          // Clean up database handles
          SQLDisconnect(dbc);
          SQLFreeHandle(SQL_HANDLE_DBC, dbc);
          SQLFreeHandle(SQL_HANDLE_ENV, henv);
      }




     
    



private: System::Void rqs_btn_Click(System::Object^ sender, System::EventArgs^ e) {
    // Initialize ODBC handles
    SQLHENV env = NULL;
    SQLHDBC dbc = NULL;
    SQLRETURN ret;

    // Allocate environment handle
    ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
    if (!SQL_SUCCEEDED(ret)) {
        MessageBox::Show("Failed to allocate environment handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    // Set ODBC version
    ret = SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
    if (!SQL_SUCCEEDED(ret)) {
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        MessageBox::Show("Failed to set ODBC version.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    // Allocate connection handle
    ret = SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);
    if (!SQL_SUCCEEDED(ret)) {
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        MessageBox::Show("Failed to allocate connection handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    // Connect to database
    SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
    SQLWCHAR outConnStr[1024];
    SQLSMALLINT outConnStrLen;
    ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, outConnStr, sizeof(outConnStr) / sizeof(SQLWCHAR), &outConnStrLen, SQL_DRIVER_COMPLETE);
    if (!SQL_SUCCEEDED(ret) && ret != SQL_SUCCESS_WITH_INFO) {
        show_error(dbc, SQL_HANDLE_DBC);
        SQLFreeHandle(SQL_HANDLE_DBC, dbc);
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        return;
    }

    // Pin the connection handle
    pin_ptr<SQLHDBC> pinnedDbc = &dbc;

    // Fetch unique stations from Trains table
    SQLHSTMT hStmt;
    std::vector<std::string> stationList;

    ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &hStmt);
    if (!SQL_SUCCEEDED(ret)) {
        show_error(dbc, SQL_HANDLE_DBC);
        SQLDisconnect(dbc);
        SQLFreeHandle(SQL_HANDLE_DBC, dbc);
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        MessageBox::Show("Failed to allocate statement handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    const char* query = "SELECT DISTINCT Station FROM Trains";
    ret = SQLExecDirectA(hStmt, (SQLCHAR*)query, SQL_NTS);
    if (!SQL_SUCCEEDED(ret)) {
        show_error(hStmt, SQL_HANDLE_STMT);
        SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
        SQLDisconnect(dbc);
        SQLFreeHandle(SQL_HANDLE_DBC, dbc);
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        MessageBox::Show("Failed to retrieve stations.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    char station[256];
    SQLLEN len;
    while (SQL_SUCCEEDED(SQLFetch(hStmt))) {
        ret = SQLGetData(hStmt, 1, SQL_C_CHAR, station, sizeof(station), &len);
        if (SQL_SUCCEEDED(ret)) {
            stationList.push_back(station);
        }
    }
    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);

    if (stationList.empty()) {
        SQLDisconnect(dbc);
        SQLFreeHandle(SQL_HANDLE_DBC, dbc);
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        MessageBox::Show("No stations found.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    // Convert stations to managed array
    array<String^>^ stations = gcnew array<String^>(stationList.size());
    for (size_t i = 0; i < stationList.size(); ++i) {
        stations[i] = msclr::interop::marshal_as<String^>(stationList[i]);
    }

    // Create dialog form
    System::Windows::Forms::Form^ dialog = gcnew System::Windows::Forms::Form();
    dialog->Text = "Place New Order";
    dialog->Size = System::Drawing::Size(400, 500);
    dialog->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
    dialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
    dialog->MaximizeBox = false;
    dialog->MinimizeBox = false;

    // Create controls
    System::Windows::Forms::ComboBox^ startStationCombo = gcnew System::Windows::Forms::ComboBox();
    System::Windows::Forms::ComboBox^ endStationCombo = gcnew System::Windows::Forms::ComboBox();
    System::Windows::Forms::TextBox^ trainNumText = gcnew System::Windows::Forms::TextBox();
    System::Windows::Forms::ComboBox^ orderTypeCombo = gcnew System::Windows::Forms::ComboBox();
    System::Windows::Forms::TextBox^ notesText = gcnew System::Windows::Forms::TextBox();
    System::Windows::Forms::TextBox^ weightText = gcnew System::Windows::Forms::TextBox();
    System::Windows::Forms::Button^ okButton = gcnew System::Windows::Forms::Button();
    System::Windows::Forms::Button^ cancelButton = gcnew System::Windows::Forms::Button();

    // Labels
    System::Windows::Forms::Label^ startLabel = gcnew System::Windows::Forms::Label();
    System::Windows::Forms::Label^ endLabel = gcnew System::Windows::Forms::Label();
    System::Windows::Forms::Label^ trainLabel = gcnew System::Windows::Forms::Label();
    System::Windows::Forms::Label^ typeLabel = gcnew System::Windows::Forms::Label();
    System::Windows::Forms::Label^ notesLabel = gcnew System::Windows::Forms::Label();
    System::Windows::Forms::Label^ weightLabel = gcnew System::Windows::Forms::Label();

    // Set control properties
    startLabel->Text = "Start Station:";
    startLabel->Location = System::Drawing::Point(20, 20);
    startStationCombo->Location = System::Drawing::Point(120, 20);
    startStationCombo->Size = System::Drawing::Size(200, 25);
    startStationCombo->Items->AddRange(stations);

    endLabel->Text = "End Station:";
    endLabel->Location = System::Drawing::Point(20, 60);
    endStationCombo->Location = System::Drawing::Point(120, 60);
    endStationCombo->Size = System::Drawing::Size(200, 25);
    endStationCombo->Items->AddRange(stations);

    trainLabel->Text = "Train Number:";
    trainLabel->Location = System::Drawing::Point(20, 100);
    trainNumText->Location = System::Drawing::Point(120, 100);
    trainNumText->Size = System::Drawing::Size(200, 25);

    typeLabel->Text = "Order Type:";
    typeLabel->Location = System::Drawing::Point(20, 140);
    orderTypeCombo->Location = System::Drawing::Point(120, 140);
    orderTypeCombo->Size = System::Drawing::Size(200, 25);
    array<String^>^ orderTypes = gcnew array<String^>{"Medicine", "Food", "Tools", "Things able to break", "Others"};
    orderTypeCombo->Items->AddRange(orderTypes);

    notesLabel->Text = "Notes:";
    notesLabel->Location = System::Drawing::Point(20, 180);
    notesText->Location = System::Drawing::Point(120, 180);
    notesText->Size = System::Drawing::Size(200, 100);
    notesText->Multiline = true;

    weightLabel->Text = "Weight (kg):";
    weightLabel->Location = System::Drawing::Point(20, 300);
    weightText->Location = System::Drawing::Point(120, 300);
    weightText->Size = System::Drawing::Size(200, 25);

    okButton->Text = "OK";
    okButton->Location = System::Drawing::Point(120, 350);
    okButton->Size = System::Drawing::Size(80, 30);
    okButton->DialogResult = System::Windows::Forms::DialogResult::OK;

    cancelButton->Text = "Cancel";
    cancelButton->Location = System::Drawing::Point(220, 350);
    cancelButton->Size = System::Drawing::Size(80, 30);
    cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;

    // Add controls to dialog
    dialog->Controls->AddRange(gcnew array<System::Windows::Forms::Control^>{
        startLabel, startStationCombo,
            endLabel, endStationCombo,
            trainLabel, trainNumText,
            typeLabel, orderTypeCombo,
            notesLabel, notesText,
            weightLabel, weightText,
            okButton, cancelButton
    });

    dialog->AcceptButton = okButton;
    dialog->CancelButton = cancelButton;

    // Show dialog and process input
    if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
        // Validate inputs
        if (startStationCombo->SelectedIndex == -1 || endStationCombo->SelectedIndex == -1 ||
            String::IsNullOrEmpty(trainNumText->Text) || orderTypeCombo->SelectedIndex == -1 ||
            String::IsNullOrEmpty(weightText->Text)) {
            SQLDisconnect(dbc);
            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
            SQLFreeHandle(SQL_HANDLE_ENV, env);
            MessageBox::Show("Please fill all required fields.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        double weight;
        if (!Double::TryParse(weightText->Text, weight) || weight <= 0) {
            SQLDisconnect(dbc);
            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
            SQLFreeHandle(SQL_HANDLE_ENV, env);
            MessageBox::Show("Invalid weight value.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        // Convert managed strings to std::string
        std::string startStation = msclr::interop::marshal_as<std::string>(startStationCombo->SelectedItem->ToString());
        std::string endStation = msclr::interop::marshal_as<std::string>(endStationCombo->SelectedItem->ToString());
        std::string trainNum = msclr::interop::marshal_as<std::string>(trainNumText->Text);
        std::string orderType = msclr::interop::marshal_as<std::string>(orderTypeCombo->SelectedItem->ToString());
        std::string notes = msclr::interop::marshal_as<std::string>(notesText->Text);

        // Determine priority based on order type
        int priority;
        if (orderType == "Medicine") {
            priority = 5;
        }
        else if (orderType == "Food") {
            priority = 4;
        }
        else if (orderType == "Tools") {
            priority = 3;
        }
        else if (orderType == "Things able to break") {
            priority = 2;
        }
		else if (orderType == "Others") {
			priority = 1;
		}
        else {
            SQLDisconnect(dbc);
            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
            SQLFreeHandle(SQL_HANDLE_ENV, env);
            MessageBox::Show("Invalid order type selected.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        // Insert order into database
        ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &hStmt);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(dbc, SQL_HANDLE_DBC);
            SQLDisconnect(dbc);
            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
            SQLFreeHandle(SQL_HANDLE_ENV, env);
            MessageBox::Show("Failed to allocate statement handle for order insertion.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        const char* insertQuery = "INSERT INTO Orders (s_station, TrainNum, Priority, OrderType, Notes, Capacity, end_station, CustomerID) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?)";
        ret = SQLPrepareA(hStmt, (SQLCHAR*)insertQuery, SQL_NTS);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(hStmt, SQL_HANDLE_STMT);
            SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
            SQLDisconnect(dbc);
            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
            SQLFreeHandle(SQL_HANDLE_ENV, env);
            MessageBox::Show("Failed to prepare order insertion query.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        // Bind parameters
        SQLLEN cbStr = SQL_NTS;
        SQLLEN cbDouble = sizeof(double);
        SQLLEN cbInt = sizeof(int);

        ret = SQLBindParameter(hStmt, 1,  SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 255, 0, (SQLPOINTER)startStation.c_str(), 0, &cbStr);
        ret |= SQLBindParameter(hStmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 50, 0, (SQLPOINTER)trainNum.c_str(), 0, &cbStr);
        ret |= SQLBindParameter(hStmt, 3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &priority, 0, &cbInt);
        ret |= SQLBindParameter(hStmt, 4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 50, 0, (SQLPOINTER)orderType.c_str(), 0, &cbStr);
        ret |= SQLBindParameter(hStmt, 5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 1000, 0, (SQLPOINTER)notes.c_str(), 0, &cbStr);
        ret |= SQLBindParameter(hStmt, 6, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &weight, 0, &cbDouble);
        ret |= SQLBindParameter(hStmt, 7, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 255, 0, (SQLPOINTER)endStation.c_str(), 0, &cbStr);
        ret |= SQLBindParameter(hStmt, 8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &idd, 0, &cbInt);

        if (!SQL_SUCCEEDED(ret)) {
            show_error(hStmt, SQL_HANDLE_STMT);
            SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
            SQLDisconnect(dbc);
            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
            SQLFreeHandle(SQL_HANDLE_ENV, env);
            MessageBox::Show("Failed to bind parameters for order insertion.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        ret = SQLExecute(hStmt);
        if (SQL_SUCCEEDED(ret)) {
            MessageBox::Show("Order placed successfully!", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else {
            show_error(hStmt, SQL_HANDLE_STMT);
            MessageBox::Show("Failed to insert order.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }

        SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    }

    // Clean up database connection  Marshal
    SQLDisconnect(dbc);
    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    SQLFreeHandle(SQL_HANDLE_ENV, env);
}


private: System::Void notifications_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
}

       //insert problems

       private: System::Void button6_Click_1(System::Object^ sender, System::EventArgs^ e) {
           // Initialize ODBC handles
           SQLHENV env = NULL;
           SQLHDBC dbc = NULL;
           SQLRETURN ret;

           // Allocate environment handle
           ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
           if (!SQL_SUCCEEDED(ret)) {
               MessageBox::Show("Failed to allocate environment handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
               return;
           }

           // Set ODBC version
           ret = SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
           if (!SQL_SUCCEEDED(ret)) {
               SQLFreeHandle(SQL_HANDLE_ENV, env);
               MessageBox::Show("Failed to set ODBC version.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
               return;
           }

           // Allocate connection handle
           ret = SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);
           if (!SQL_SUCCEEDED(ret)) {
               SQLFreeHandle(SQL_HANDLE_ENV, env);
               MessageBox::Show("Failed to allocate connection handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
               return;
           }

           // Connect to database
           SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
           SQLWCHAR outConnStr[1024];
           SQLSMALLINT outConnStrLen;
           ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, outConnStr, sizeof(outConnStr) / sizeof(SQLWCHAR), &outConnStrLen, SQL_DRIVER_COMPLETE);
           if (!SQL_SUCCEEDED(ret) && ret != SQL_SUCCESS_WITH_INFO) {
               show_error(dbc, SQL_HANDLE_DBC);
               SQLFreeHandle(SQL_HANDLE_DBC, dbc);
               SQLFreeHandle(SQL_HANDLE_ENV, env);
               MessageBox::Show("Failed to connect to database.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
               return;
           }

           // Pin the connection handle
           pin_ptr<SQLHDBC> pinnedDbc = &dbc;

           // Create dialog form for complaint input
           System::Windows::Forms::Form^ dialog = gcnew System::Windows::Forms::Form();
           dialog->Text = "Submit Complaint";
           dialog->Size = System::Drawing::Size(400, 400);
           dialog->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
           dialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
           dialog->MaximizeBox = false;
           dialog->MinimizeBox = false;

           // Create controls
           System::Windows::Forms::ComboBox^ complaintTypeCombo = gcnew System::Windows::Forms::ComboBox();
           System::Windows::Forms::TextBox^ descriptionText = gcnew System::Windows::Forms::TextBox();
           System::Windows::Forms::TextBox^ carNumText = gcnew System::Windows::Forms::TextBox();
           System::Windows::Forms::Button^ okButton = gcnew System::Windows::Forms::Button();
           System::Windows::Forms::Button^ cancelButton = gcnew System::Windows::Forms::Button();

           // Labels
           System::Windows::Forms::Label^ typeLabel = gcnew System::Windows::Forms::Label();
           System::Windows::Forms::Label^ descriptionLabel = gcnew System::Windows::Forms::Label();
           System::Windows::Forms::Label^ carNumLabel = gcnew System::Windows::Forms::Label();

           // Set control properties
           typeLabel->Text = "Complaint Type:";
           typeLabel->Location = System::Drawing::Point(20, 20);
           complaintTypeCombo->Location = System::Drawing::Point(120, 20);
           complaintTypeCombo->Size = System::Drawing::Size(200, 25);
           array<String^>^ complaintTypes = gcnew array<String^>{
               "Cleanliness problem",
                   "Something lost problem",
                   "Theft problem",
                   "Clash problem",
                   "Other problems",
                   "Health problem",
                   "Fire problem"
           };
           complaintTypeCombo->Items->AddRange(complaintTypes);

           descriptionLabel->Text = "Description:";
           descriptionLabel->Location = System::Drawing::Point(20, 60);
           descriptionText->Location = System::Drawing::Point(120, 60);
           descriptionText->Size = System::Drawing::Size(200, 100);
           descriptionText->Multiline = true;
           descriptionText->MaxLength = 500;

           carNumLabel->Text = "Car Number:";
           carNumLabel->Location = System::Drawing::Point(20, 180);
           carNumText->Location = System::Drawing::Point(120, 180);
           carNumText->Size = System::Drawing::Size(200, 25);

           okButton->Text = "Submit";
           okButton->Location = System::Drawing::Point(120, 230);
           okButton->Size = System::Drawing::Size(80, 30);
           okButton->DialogResult = System::Windows::Forms::DialogResult::OK;

           cancelButton->Text = "Cancel";
           cancelButton->Location = System::Drawing::Point(220, 230);
           cancelButton->Size = System::Drawing::Size(80, 30);
           cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;

           // Add controls to dialog
           dialog->Controls->AddRange(gcnew array<System::Windows::Forms::Control^>{
               typeLabel, complaintTypeCombo,
                   descriptionLabel, descriptionText,
                   carNumLabel, carNumText,
                   okButton, cancelButton
           });

           dialog->AcceptButton = okButton;
           dialog->CancelButton = cancelButton;

           // Show dialog and process input
           if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
               // Validate all inputs
               if (complaintTypeCombo->SelectedIndex == -1) {
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Please select a complaint type.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }
               if (String::IsNullOrWhiteSpace(descriptionText->Text)) {
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Please enter a description.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }
               if (String::IsNullOrWhiteSpace(carNumText->Text)) {
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Please enter a car number.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }

               // Convert inputs to native types
               std::wstring problemTypeStr = msclr::interop::marshal_as<std::wstring>(complaintTypeCombo->SelectedItem->ToString());
               std::wstring descriptionInput = msclr::interop::marshal_as<std::wstring>(descriptionText->Text);
               std::wstring carNumInputStr = msclr::interop::marshal_as<std::wstring>(carNumText->Text);

               // Validate description length
               if (descriptionInput.length() > 500) {
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Description must not exceed 500 characters.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }

               // Validate car number
               int carNum;
               try {
                   carNum = std::stoi(carNumInputStr);
                   if (carNum <= 0) {
                       SQLDisconnect(dbc);
                       SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                       SQLFreeHandle(SQL_HANDLE_ENV, env);
                       MessageBox::Show("Car number must be a positive integer.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                       return;
                   }
               }
               catch (const std::exception&) {
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Invalid car number. Please enter a valid integer.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }

               // Define complaint types with priorities
              
               std::vector<ComplaintTypeInfo> complaintTypesNative = {
                   {L"Cleanliness problem", 1},
                   {L"Something lost problem", 2},
                   {L"Theft problem", 3},
                   {L"Clash problem", 4},
                   {L"Other problems", 4},
                   {L"Health problem", 5},
                   {L"Fire problem", 6}
               };

               // Find priority for selected complaint type
               int problemPriority = 0;
               for (const auto& type : complaintTypesNative) {
                   if (type.typeName == problemTypeStr) {
                       problemPriority = type.priority;
                       break;
                   }
               }

               // Prepare description
               SQLWCHAR descriptionW[501] = { 0 };
               SQLLEN descriptionLen;
               wcsncpy_s(descriptionW, 501, descriptionInput.c_str(), _TRUNCATE);
               descriptionLen = wcslen(descriptionW) * sizeof(SQLWCHAR);

               // Prepare car number
               SQLLEN carNumLen = 0;

               // --- Step 0: Validate logged-in customer ---
               if (idd <= 0) {
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("No valid customer logged in. Cannot submit complaint.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }
               int customerID = idd;

               // --- Start Transaction ---
               ret = SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, 0);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(dbc, SQL_HANDLE_DBC);
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Failed to turn off auto-commit.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }

               // --- Step 1: Check if the customer has a BarcodeID ---
               SQLHSTMT stmtCustomer = SQL_NULL_HSTMT;
               int customerBarcodeID = 0;
               SQLLEN barcodeIdLen = SQL_NULL_DATA;

               ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &stmtCustomer);
               SQLWCHAR queryCustomer[] = L"SELECT BarcodeID FROM Customers WHERE CustomerID = ?";
               ret = SQLPrepare(stmtCustomer, queryCustomer, SQL_NTS);
               ret = SQLBindParameter(stmtCustomer, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &customerID, 0, NULL);
               ret = SQLExecute(stmtCustomer);

               if (SQL_SUCCEEDED(ret)) {
                   ret = SQLBindCol(stmtCustomer, 1, SQL_C_SLONG, &customerBarcodeID, sizeof(customerBarcodeID), &barcodeIdLen);
                   ret = SQLFetch(stmtCustomer);

                   if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
                       if (barcodeIdLen == SQL_NULL_DATA || customerBarcodeID <= 0) {
                           SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
                           SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                           SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                           SQLDisconnect(dbc);
                           SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                           SQLFreeHandle(SQL_HANDLE_ENV, env);
                           MessageBox::Show("You do not have a Barcode assigned to your account. Cannot submit a complaint.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                           return;
                       }
                   }
                   else if (ret == SQL_NO_DATA) {
                       SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
                       SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                       SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                       SQLDisconnect(dbc);
                       SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                       SQLFreeHandle(SQL_HANDLE_ENV, env);
                       MessageBox::Show("Customer record not found. Cannot submit complaint.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                       return;
                   }
                   else {
                       show_error(stmtCustomer, SQL_HANDLE_STMT);
                       SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
                       SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                       SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                       SQLDisconnect(dbc);
                       SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                       SQLFreeHandle(SQL_HANDLE_ENV, env);
                       MessageBox::Show("Error fetching customer data.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                       return;
                   }
               }
               else {
                   show_error(stmtCustomer, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Error executing customer check query.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }
               SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);

               // --- Step 2: Get the TrainNum associated with the BarcodeID ---
               SQLHSTMT stmtBarcode = SQL_NULL_HSTMT;
               SQLWCHAR trainNumW[101] = { 0 };
               SQLLEN trainNumLen = SQL_NULL_DATA;

               ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &stmtBarcode);
               SQLWCHAR queryBarcode[] = L"SELECT TrainNum FROM Barcode WHERE BarcodeID = ?";
               ret = SQLPrepare(stmtBarcode, queryBarcode, SQL_NTS);
               ret = SQLBindParameter(stmtBarcode, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &customerBarcodeID, 0, NULL);
               ret = SQLExecute(stmtBarcode);

               if (SQL_SUCCEEDED(ret)) {
                   ret = SQLBindCol(stmtBarcode, 1, SQL_C_WCHAR, trainNumW, sizeof(trainNumW), &trainNumLen);
                   ret = SQLFetch(stmtBarcode);

                   if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
                       if (trainNumLen == SQL_NULL_DATA || trainNumLen <= 0 || trainNumW[0] == L'\0') {
                           SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
                           SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                           SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                           SQLDisconnect(dbc);
                           SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                           SQLFreeHandle(SQL_HANDLE_ENV, env);
                           MessageBox::Show("Your barcode is not associated with a specific Train Number. Cannot submit complaint.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                           return;
                       }
                       if (trainNumLen > 0 && trainNumLen < sizeof(trainNumW) - sizeof(SQLWCHAR)) {
                           trainNumW[trainNumLen / sizeof(SQLWCHAR)] = L'\0';
                       }
                       else if (trainNumLen >= sizeof(trainNumW) - sizeof(SQLWCHAR)) {
                           trainNumW[100] = L'\0';
                       }
                       MessageBox::Show("Complaint will be associated with Train Number: " + msclr::interop::marshal_as<String^>(trainNumW), "Information", MessageBoxButtons::OK, MessageBoxIcon::Information);
                   }
                   else if (ret == SQL_NO_DATA) {
                       SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
                       SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                       SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                       SQLDisconnect(dbc);
                       SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                       SQLFreeHandle(SQL_HANDLE_ENV, env);
                       MessageBox::Show("Barcode exists but not found in Barcode table linking to a train. Data inconsistency.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                       return;
                   }
                   else {
                       show_error(stmtBarcode, SQL_HANDLE_STMT);
                       SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
                       SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                       SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                       SQLDisconnect(dbc);
                       SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                       SQLFreeHandle(SQL_HANDLE_ENV, env);
                       MessageBox::Show("Error fetching barcode/train data.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                       return;
                   }
               }
               else {
                   show_error(stmtBarcode, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Error executing barcode check query.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }
               SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);

               // --- Step 4: Insert into Problems Table ---
               SQLHSTMT stmtInsertComplaint = SQL_NULL_HSTMT;
               ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &stmtInsertComplaint);
               SQLWCHAR queryInsert[] = L"INSERT INTO Problems (Priority, ProblemType, Description, CarNum, TrainNum) VALUES (?, ?, ?, ?, ?)";
               ret = SQLPrepare(stmtInsertComplaint, queryInsert, SQL_NTS);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtInsertComplaint, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtInsertComplaint);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Error preparing complaint insert query.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }

               // Bind parameters
               SQLLEN problemTypeLen = wcslen(problemTypeStr.c_str()) * sizeof(SQLWCHAR);
               ret = SQLBindParameter(stmtInsertComplaint, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &problemPriority, 0, NULL);
               ret |= SQLBindParameter(stmtInsertComplaint, 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 100, 0, (SQLPOINTER)problemTypeStr.c_str(), 0, &problemTypeLen);
               ret |= SQLBindParameter(stmtInsertComplaint, 3, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 500, 0, descriptionW, sizeof(descriptionW), &descriptionLen);
               ret |= SQLBindParameter(stmtInsertComplaint, 4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &carNum, 0, &carNumLen);
               ret |= SQLBindParameter(stmtInsertComplaint, 5, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 100, 0, trainNumW, sizeof(trainNumW), &trainNumLen);

               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtInsertComplaint, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtInsertComplaint);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Error binding parameters for complaint insert.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }

               // Execute insert
               ret = SQLExecute(stmtInsertComplaint);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(stmtInsertComplaint, SQL_HANDLE_STMT);
                   SQLFreeHandle(SQL_HANDLE_STMT, stmtInsertComplaint);
                   SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Error inserting complaint into database.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }

               // Get the generated ProblemID
               SQLINTEGER generatedProblemID = 0;
               SQLHSTMT stmtGetID = SQL_NULL_HSTMT;
               ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &stmtGetID);
               SQLWCHAR queryGetID[] = L"SELECT SCOPE_IDENTITY()";
               ret = SQLExecDirect(stmtGetID, queryGetID, SQL_NTS);
               if (SQL_SUCCEEDED(ret)) {
                   ret = SQLBindCol(stmtGetID, 1, SQL_C_SLONG, &generatedProblemID, sizeof(generatedProblemID), NULL);
                   ret = SQLFetch(stmtGetID);
                   if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
                       MessageBox::Show("Complaint submitted successfully with Problem ID: " + generatedProblemID, "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
                   }
               }
               SQLFreeHandle(SQL_HANDLE_STMT, stmtGetID);
               SQLFreeHandle(SQL_HANDLE_STMT, stmtInsertComplaint);

               // --- Step 5: Commit Transaction ---
               ret = SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_COMMIT);
               if (!SQL_SUCCEEDED(ret)) {
                   show_error(dbc, SQL_HANDLE_DBC);
                   SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
                   SQLDisconnect(dbc);
                   SQLFreeHandle(SQL_HANDLE_DBC, dbc);
                   SQLFreeHandle(SQL_HANDLE_ENV, env);
                   MessageBox::Show("Failed to commit the complaint transaction.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                   return;
               }

               // --- Restore Auto-commit ---
               SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
           }

           // Clean up database connection
           SQLDisconnect(dbc);
           SQLFreeHandle(SQL_HANDLE_DBC, dbc);
           SQLFreeHandle(SQL_HANDLE_ENV, env);
       }














      
    //private: System::Void button6_Click_1(System::Object^ sender, System::EventArgs^ e) {
    //    // Initialize ODBC handles
    //    SQLHENV env = NULL;
    //    SQLHDBC dbc = NULL;
    //    SQLRETURN ret;

    //    // Allocate environment handle
    //    ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
    //    if (!SQL_SUCCEEDED(ret)) {
    //        MessageBox::Show("Failed to allocate environment handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //        return;
    //    }

    //    // Set ODBC version
    //    ret = SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
    //    if (!SQL_SUCCEEDED(ret)) {
    //        SQLFreeHandle(SQL_HANDLE_ENV, env);
    //        MessageBox::Show("Failed to set ODBC version.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //        return;
    //    }

    //    // Allocate connection handle
    //    ret = SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);
    //    if (!SQL_SUCCEEDED(ret)) {
    //        SQLFreeHandle(SQL_HANDLE_ENV, env);
    //        MessageBox::Show("Failed to allocate connection handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //        return;
    //    }

    //    // Connect to database
    //    SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
    //    SQLWCHAR outConnStr[1024];
    //    SQLSMALLINT outConnStrLen;
    //    ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, outConnStr, sizeof(outConnStr) / sizeof(SQLWCHAR), &outConnStrLen, SQL_DRIVER_COMPLETE);
    //    if (!SQL_SUCCEEDED(ret) && ret != SQL_SUCCESS_WITH_INFO) {
    //        show_error(dbc, SQL_HANDLE_DBC);
    //        SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //        SQLFreeHandle(SQL_HANDLE_ENV, env);
    //        MessageBox::Show("Failed to connect to database.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //        return;
    //    }

    //    // Pin the connection handle
    //    pin_ptr<SQLHDBC> pinnedDbc = &dbc;

    //    // Create dialog form for complaint input
    //    System::Windows::Forms::Form^ dialog = gcnew System::Windows::Forms::Form();
    //    dialog->Text = "Submit Complaint";
    //    dialog->Size = System::Drawing::Size(400, 400);
    //    dialog->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
    //    dialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
    //    dialog->MaximizeBox = false;
    //    dialog->MinimizeBox = false;

    //    // Create controls
    //    System::Windows::Forms::ComboBox^ complaintTypeCombo = gcnew System::Windows::Forms::ComboBox();
    //    System::Windows::Forms::TextBox^ descriptionText = gcnew System::Windows::Forms::TextBox();
    //    System::Windows::Forms::TextBox^ carNumText = gcnew System::Windows::Forms::TextBox();
    //    System::Windows::Forms::Button^ okButton = gcnew System::Windows::Forms::Button();
    //    System::Windows::Forms::Button^ cancelButton = gcnew System::Windows::Forms::Button();

    //    // Labels
    //    System::Windows::Forms::Label^ typeLabel = gcnew System::Windows::Forms::Label();
    //    System::Windows::Forms::Label^ descriptionLabel = gcnew System::Windows::Forms::Label();
    //    System::Windows::Forms::Label^ carNumLabel = gcnew System::Windows::Forms::Label();

    //    // Set control properties
    //    typeLabel->Text = "Complaint Type:";
    //    typeLabel->Location = System::Drawing::Point(20, 20);
    //    complaintTypeCombo->Location = System::Drawing::Point(120, 20);
    //    complaintTypeCombo->Size = System::Drawing::Size(200, 25);
    //    array<String^>^ complaintTypes = gcnew array<String^>{
    //        "Cleanliness problem",
    //            "Something lost problem",
    //            "Theft problem",
    //            "Clash problem",
    //            "Other problems",
    //            "Health problem",
    //            "Fire problem"
    //    };
    //    complaintTypeCombo->Items->AddRange(complaintTypes);

    //    descriptionLabel->Text = "Description:";
    //    descriptionLabel->Location = System::Drawing::Point(20, 60);
    //    descriptionText->Location = System::Drawing::Point(120, 60);
    //    descriptionText->Size = System::Drawing::Size(200, 100);
    //    descriptionText->Multiline = true;
    //    descriptionText->MaxLength = 500;

    //    carNumLabel->Text = "Car Number:";
    //    carNumLabel->Location = System::Drawing::Point(20, 180);
    //    carNumText->Location = System::Drawing::Point(120, 180);
    //    carNumText->Size = System::Drawing::Size(200, 25);

    //    okButton->Text = "Submit";
    //    okButton->Location = System::Drawing::Point(120, 230);
    //    okButton->Size = System::Drawing::Size(80, 30);
    //    okButton->DialogResult = System::Windows::Forms::DialogResult::OK;

    //    cancelButton->Text = "Cancel";
    //    cancelButton->Location = System::Drawing::Point(220, 230);
    //    cancelButton->Size = System::Drawing::Size(80, 30);
    //    cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;

    //    // Add controls to dialog
    //    dialog->Controls->AddRange(gcnew array<System::Windows::Forms::Control^>{
    //        typeLabel, complaintTypeCombo,
    //            descriptionLabel, descriptionText,
    //            carNumLabel, carNumText,
    //            okButton, cancelButton
    //    });


    //    
    //    dialog->AcceptButton = okButton;
    //    dialog->CancelButton = cancelButton;

    //    // Show dialog and process input
    //    if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
    //        // Validate complaint type
    //        if (complaintTypeCombo->SelectedIndex == -1) {
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("Please select a complaint type.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }

    //        // Convert inputs to native types
    //        std::wstring problemTypeStr = msclr::interop::marshal_as<std::wstring>(complaintTypeCombo->SelectedItem->ToString());
    //        std::wstring descriptionInput = msclr::interop::marshal_as<std::wstring>(descriptionText->Text);
    //        std::wstring carNumInputStr = msclr::interop::marshal_as<std::wstring>(carNumText->Text);

    //        // Define complaint types with priorities
    //        std::vector<ComplaintTypeInfo> complaintTypesNative = {
    //            {L"Cleanliness problem", 1},
    //            {L"Something lost problem", 2},
    //            {L"Theft problem", 3},
    //            {L"Clash problem", 4},
    //            {L"Other problems", 4},
    //            {L"Health problem", 5},
    //            {L"Fire problem", 6}
    //        };

    //        // Find priority for selected complaint type
    //        int problemPriority = 0;
    //        for (const auto& type : complaintTypesNative) {
    //            if (type.typeName == problemTypeStr) {
    //                problemPriority = type.priority;
    //                break;
    //            }
    //        }

    //        // Prepare description
    //        SQLWCHAR descriptionW[501] = { 0 };
    //        SQLLEN descriptionLen = SQL_NULL_DATA;
    //        if (!descriptionInput.empty() && descriptionInput.length() < 501) {
    //            wcsncpy_s(descriptionW, 501, descriptionInput.c_str(), _TRUNCATE);
    //            descriptionLen = wcslen(descriptionW) * sizeof(SQLWCHAR);
    //        }
    //        else if (descriptionInput.length() >= 501) {
    //            wcsncpy_s(descriptionW, 501, descriptionInput.c_str(), 500);
    //            descriptionW[500] = L'\0';
    //            descriptionLen = wcslen(descriptionW) * sizeof(SQLWCHAR);
    //        }

    //        // Prepare car number
    //        int carNum = 0;
    //        SQLLEN carNumLen = SQL_NULL_DATA;
    //        if (!carNumInputStr.empty()) {
    //            try {
    //                carNum = std::stoi(carNumInputStr);
    //                carNumLen = 0;
    //            }
    //            catch (const std::exception&) {
    //                SQLDisconnect(dbc);
    //                SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //                SQLFreeHandle(SQL_HANDLE_ENV, env);
    //                MessageBox::Show("Invalid car number. Please enter a valid number or leave empty.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //                return;
    //            }
    //        }

    //        // --- Step 0: Validate logged-in customer ---
    //        if (idd <= 0) {
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("No valid customer logged in. Cannot submit complaint.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }
    //        int customerID = idd;

    //        // --- Start Transaction ---
    //        ret = SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, 0);
    //        if (!SQL_SUCCEEDED(ret)) {
    //            show_error(dbc, SQL_HANDLE_DBC);
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("Failed to turn off auto-commit.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }

    //        // --- Step 1: Check if the customer has a BarcodeID ---
    //        SQLHSTMT stmtCustomer = SQL_NULL_HSTMT;
    //        int customerBarcodeID = 0;
    //        SQLLEN barcodeIdLen = SQL_NULL_DATA;

    //        ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &stmtCustomer);
    //        SQLWCHAR queryCustomer[] = L"SELECT BarcodeID FROM Customers WHERE CustomerID = ?";
    //        ret = SQLPrepare(stmtCustomer, queryCustomer, SQL_NTS);
    //        ret = SQLBindParameter(stmtCustomer, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &customerID, 0, NULL);
    //        ret = SQLExecute(stmtCustomer);

    //        if (SQL_SUCCEEDED(ret)) {
    //            ret = SQLBindCol(stmtCustomer, 1, SQL_C_SLONG, &customerBarcodeID, sizeof(customerBarcodeID), &barcodeIdLen);
    //            ret = SQLFetch(stmtCustomer);

    //            if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
    //                if (barcodeIdLen == SQL_NULL_DATA || customerBarcodeID <= 0) {
    //                    SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
    //                    SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //                    SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //                    SQLDisconnect(dbc);
    //                    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //                    SQLFreeHandle(SQL_HANDLE_ENV, env);
    //                    MessageBox::Show("You do not have a Barcode assigned to your account. Cannot submit a complaint.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //                    return;
    //                }
    //            }
    //            else if (ret == SQL_NO_DATA) {
    //                SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
    //                SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //                SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //                SQLDisconnect(dbc);
    //                SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //                SQLFreeHandle(SQL_HANDLE_ENV, env);
    //                MessageBox::Show("Customer record not found. Cannot submit complaint.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //                return;
    //            }
    //            else {
    //                show_error(stmtCustomer, SQL_HANDLE_STMT);
    //                SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
    //                SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //                SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //                SQLDisconnect(dbc);
    //                SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //                SQLFreeHandle(SQL_HANDLE_ENV, env);
    //                MessageBox::Show("Error fetching customer data.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //                return;
    //            }
    //        }
    //        else {
    //            show_error(stmtCustomer, SQL_HANDLE_STMT);
    //            SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);
    //            SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //            SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("Error executing customer check query.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }
    //        SQLFreeHandle(SQL_HANDLE_STMT, stmtCustomer);

    //        // --- Step 2: Get the TrainNum associated with the BarcodeID ---
    //        SQLHSTMT stmtBarcode = SQL_NULL_HSTMT;
    //        SQLWCHAR trainNumW[101] = { 0 };
    //        SQLLEN trainNumLen = SQL_NULL_DATA;

    //        ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &stmtBarcode);
    //        SQLWCHAR queryBarcode[] = L"SELECT TrainNum FROM Barcode WHERE BarcodeID = ?";
    //        ret = SQLPrepare(stmtBarcode, queryBarcode, SQL_NTS);
    //        ret = SQLBindParameter(stmtBarcode, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &customerBarcodeID, 0, NULL);
    //        ret = SQLExecute(stmtBarcode);

    //        if (SQL_SUCCEEDED(ret)) {
    //            ret = SQLBindCol(stmtBarcode, 1, SQL_C_WCHAR, trainNumW, sizeof(trainNumW), &trainNumLen);
    //            ret = SQLFetch(stmtBarcode);

    //            if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
    //                if (trainNumLen == SQL_NULL_DATA || trainNumLen <= 0 || trainNumW[0] == L'\0') {
    //                    SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
    //                    SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //                    SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //                    SQLDisconnect(dbc);
    //                    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //                    SQLFreeHandle(SQL_HANDLE_ENV, env);
    //                    MessageBox::Show("Your barcode is not associated with a specific Train Number. Cannot submit complaint.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //                    return;
    //                }
    //                if (trainNumLen > 0 && trainNumLen < sizeof(trainNumW) - sizeof(SQLWCHAR)) {
    //                    trainNumW[trainNumLen / sizeof(SQLWCHAR)] = L'\0';
    //                }
    //                else if (trainNumLen >= sizeof(trainNumW) - sizeof(SQLWCHAR)) {
    //                    trainNumW[100] = L'\0';
    //                }
    //                MessageBox::Show("Complaint will be associated with Train Number: " + msclr::interop::marshal_as<String^>(trainNumW), "Information", MessageBoxButtons::OK, MessageBoxIcon::Information);
    //            }
    //            else if (ret == SQL_NO_DATA) {
    //                SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
    //                SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //                SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //                SQLDisconnect(dbc);
    //                SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //                SQLFreeHandle(SQL_HANDLE_ENV, env);
    //                MessageBox::Show("Barcode exists but not found in Barcode table linking to a train. Data inconsistency.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //                return;
    //            }
    //            else {
    //                show_error(stmtBarcode, SQL_HANDLE_STMT);
    //                SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
    //                SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //                SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //                SQLDisconnect(dbc);
    //                SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //                SQLFreeHandle(SQL_HANDLE_ENV, env);
    //                MessageBox::Show("Error fetching barcode/train data.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //                return;
    //            }
    //        }
    //        else {
    //            show_error(stmtBarcode, SQL_HANDLE_STMT);
    //            SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);
    //            SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //            SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("Error executing barcode check query.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }
    //        SQLFreeHandle(SQL_HANDLE_STMT, stmtBarcode);

    //        // --- Step 4: Insert into Problems Table ---
    //        SQLHSTMT stmtInsertComplaint = SQL_NULL_HSTMT;
    //        ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &stmtInsertComplaint);
    //        SQLWCHAR queryInsert[] = L"INSERT INTO Problems (Priority, ProblemType, Description, CarNum, TrainNum) VALUES (?, ?, ?, ?, ?)";
    //        ret = SQLPrepare(stmtInsertComplaint, queryInsert, SQL_NTS);
    //        if (!SQL_SUCCEEDED(ret)) {
    //            show_error(stmtInsertComplaint, SQL_HANDLE_STMT);
    //            SQLFreeHandle(SQL_HANDLE_STMT, stmtInsertComplaint);
    //            SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //            SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("Error preparing complaint insert query.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }

    //        // Bind parameters
    //        SQLLEN problemTypeLen = wcslen(problemTypeStr.c_str()) * sizeof(SQLWCHAR);
    //        ret = SQLBindParameter(stmtInsertComplaint, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &problemPriority, 0, NULL);
    //        ret |= SQLBindParameter(stmtInsertComplaint, 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 100, 0, (SQLPOINTER)problemTypeStr.c_str(), 0, &problemTypeLen);
    //        ret |= SQLBindParameter(stmtInsertComplaint, 3, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 500, 0, descriptionW, sizeof(descriptionW), &descriptionLen);
    //        ret |= SQLBindParameter(stmtInsertComplaint, 4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &carNum, 0, &carNumLen);
    //        ret |= SQLBindParameter(stmtInsertComplaint, 5, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_VARCHAR, 100, 0, trainNumW, sizeof(trainNumW), &trainNumLen);

    //        if (!SQL_SUCCEEDED(ret)) {
    //            show_error(stmtInsertComplaint, SQL_HANDLE_STMT);
    //            SQLFreeHandle(SQL_HANDLE_STMT, stmtInsertComplaint);
    //            SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //            SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("Error binding parameters for complaint insert.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }

    //        // Execute insert
    //        ret = SQLExecute(stmtInsertComplaint);
    //        if (!SQL_SUCCEEDED(ret)) {
    //            show_error(stmtInsertComplaint, SQL_HANDLE_STMT);
    //            SQLFreeHandle(SQL_HANDLE_STMT, stmtInsertComplaint);
    //            SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_ROLLBACK);
    //            SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("Error inserting complaint into database.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }

    //        // Get the generated ProblemID
    //        SQLINTEGER generatedProblemID = 0;
    //        SQLHSTMT stmtGetID = SQL_NULL_HSTMT;
    //        ret = SQLAllocHandle(SQL_HANDLE_STMT, *pinnedDbc, &stmtGetID);
    //        SQLWCHAR queryGetID[] = L"SELECT SCOPE_IDENTITY()";
    //        ret = SQLExecDirect(stmtGetID, queryGetID, SQL_NTS);
    //        if (SQL_SUCCEEDED(ret)) {
    //            ret = SQLBindCol(stmtGetID, 1, SQL_C_SLONG, &generatedProblemID, sizeof(generatedProblemID), NULL);
    //            ret = SQLFetch(stmtGetID);
    //            if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
    //                MessageBox::Show("Complaint submitted successfully with Problem ID: " + generatedProblemID, "Success", MessageBoxButtons::OK, MessageBoxIcon::Information); button4_Click
    //            }
    //        }
    //        SQLFreeHandle(SQL_HANDLE_STMT, stmtGetID);
    //        SQLFreeHandle(SQL_HANDLE_STMT, stmtInsertComplaint);

    //        // --- Step 5: Commit Transaction ---
    //        ret = SQLEndTran(SQL_HANDLE_DBC, dbc, SQL_COMMIT);
    //        if (!SQL_SUCCEEDED(ret)) {
    //            show_error(dbc, SQL_HANDLE_DBC);
    //            SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //            SQLDisconnect(dbc);
    //            SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //            SQLFreeHandle(SQL_HANDLE_ENV, env);
    //            MessageBox::Show("Failed to commit the complaint transaction.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    //            return;
    //        }

    //        // --- Restore Auto-commit ---
    //        SQLSetConnectAttr(dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
    //    }

    //    // Clean up database connection
    //    SQLDisconnect(dbc);
    //    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    //    SQLFreeHandle(SQL_HANDLE_ENV, env);             Your order is pending
    //}
    




bool checkOrderStatus(SQLHDBC dbc, int customerID, std::wstring& message) {
    SQLRETURN ret;
    SQLHSTMT hstmt = SQL_NULL_HSTMT;
    SQLINTEGER doneStatus = 0;
    SQLLEN doneStatusInd = 0;

    // Allocate statement handle
    ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &hstmt);
    if (!SQL_SUCCEEDED(ret)) {
        message = L"Error allocating statement handle.";
        return false;
    }

    // Prepare SQL query
    SQLWCHAR* query = (SQLWCHAR*)L"SELECT done FROM Customers WHERE CustomerID = ?";
    ret = SQLPrepare(hstmt, query, SQL_NTS);
    if (!SQL_SUCCEEDED(ret)) {
        message = L"Error preparing SQL statement.";
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
        return false;
    }

    // Bind parameters
    ret = SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &customerID, 0, NULL);
    if (!SQL_SUCCEEDED(ret)) {
        message = L"Error binding parameter.";
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
        return false;
    }

    // Execute query
    ret = SQLExecute(hstmt);
    if (!SQL_SUCCEEDED(ret)) {
        message = L"Error executing query.";
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
        return false;
    }

    // Bind column
    ret = SQLBindCol(hstmt, 1, SQL_C_SLONG, &doneStatus, sizeof(doneStatus), &doneStatusInd);
    if (!SQL_SUCCEEDED(ret)) {
        message = L"Error binding column.";
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
        return false;
    }

    // Fetch results
    ret = SQLFetch(hstmt);
    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        if (doneStatusInd == SQL_NULL_DATA) {
            message = L"Order status not available.";
        }
        else {
            message = (doneStatus == 1) ? L"Your order is accepted." : L"Order pending or you don't insert any order..";
        }
    }
    else if (ret == SQL_NO_DATA) {
        message = L"No customer found with ID: " + std::to_wstring(customerID);
    }
    else {
        message = L"Error fetching data.";
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
        return false;
    }

    // Clean up
    SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
    return true;
}

private: System::Void button12_Click(System::Object^ sender, System::EventArgs^ e) {
    // Validate customer ID
    if (idd <= 0) {
        MessageBox::Show("Invalid Customer ID.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    // Initialize ODBC environment and connection
    SQLHENV env;
    SQLHDBC dbc;
    SQLRETURN ret;

    // Allocate environment handle
    ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
    if (!SQL_SUCCEEDED(ret)) {
        MessageBox::Show("Failed to allocate environment handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    // Set ODBC version
    ret = SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
    if (!SQL_SUCCEEDED(ret)) {
        MessageBox::Show("Failed to set ODBC version.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        return;
    }

    // Allocate connection handle
    ret = SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);
    if (!SQL_SUCCEEDED(ret)) {
        MessageBox::Show("Failed to allocate connection handle.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        return;
    }

    // Connection string
    SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";
    ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);
    if (!SQL_SUCCEEDED(ret)) {
        MessageBox::Show("Database Connection Failed!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        SQLFreeHandle(SQL_HANDLE_DBC, dbc);
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        return;
    }

    // Call checkOrderStatus
    std::wstring message;
    bool result = checkOrderStatus(dbc, idd, message);

    // Display result in MessageBox
    if (result) {
        MessageBox::Show(gcnew String(message.c_str()), "Order Status", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }
    else {
        MessageBox::Show(gcnew String(message.c_str()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    // Disconnect and free memory
    SQLDisconnect(dbc);
    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    SQLFreeHandle(SQL_HANDLE_ENV, env);
}





private: System::Void orders_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
}

       void FetchAndDisplayTrains(DataGridView^ dataGridView) {
           SQLHENV env = SQL_NULL_HENV;
           SQLHDBC dbc = SQL_NULL_HDBC;
           SQLHSTMT stmt = SQL_NULL_HSTMT;
           SQLRETURN ret;

           // Connection string   distance
           SQLWCHAR connStr[] = L"DRIVER={SQL Server};SERVER=Amr\\SQLEXPRESS;DATABASE=AlgoTrain;Trusted_Connection=Yes;";

           // Variables for fetched data
           SQLWCHAR szTrainNumW[101];
           SQLINTEGER iSpeed, iDuration, iDistance, iSumCustomers;
           SQLDOUBLE dRatee;
           SQLLEN lenTrainNum, lenSpeed, lenDuration, lenDistance, lenRatee, lenSumCustomers;

           try {
               // Allocate environment handle
               ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Failed to allocate environment handle.");

               // Set ODBC version
               ret = SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Failed to set ODBC version.");

               // Allocate connection handle
               ret = SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Failed to allocate connection handle.");

               // Connect to database
               SQLWCHAR retConnStr[1024];
               SQLSMALLINT retConnStrLen;
               ret = SQLDriverConnect(dbc, NULL, connStr, SQL_NTS, retConnStr, 1024, &retConnStrLen, SQL_DRIVER_NOPROMPT);
               if (!SQL_SUCCEEDED(ret)) {
                   SQLWCHAR sqlState[6] = { 0 };
                   SQLINTEGER nativeError = 0;
                   SQLWCHAR errorMsg[SQL_MAX_MESSAGE_LENGTH] = { 0 };
                   SQLSMALLINT textLength = 0;
                   SQLGetDiagRec(SQL_HANDLE_DBC, dbc, 1, sqlState, &nativeError, errorMsg, SQL_MAX_MESSAGE_LENGTH, &textLength);
                   throw gcnew Exception(msclr::interop::marshal_as<String^>(std::wstring(errorMsg)));
               }

               // Allocate statement handle
               ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Failed to allocate statement handle.");

               // Execute query (corrected 'distanst' to 'distance')
               SQLWCHAR sqlQuery[] =
                   L"SELECT T.TrainNum, T.speed, T.duration, T.distanst, R.Ratee, R.sumofcustomers "
                   L"FROM TrainNum T "
                   L"INNER JOIN Rate R ON T.TrainNum = R.TrainNum "
                   L"ORDER BY R.Ratee DESC;";
               ret = SQLExecDirectW(stmt, sqlQuery, SQL_NTS);
               if (!SQL_SUCCEEDED(ret)) {
                   SQLWCHAR sqlState[6] = { 0 };
                   SQLINTEGER nativeError = 0;
                   SQLWCHAR errorMsg[SQL_MAX_MESSAGE_LENGTH] = { 0 };
                   SQLSMALLINT textLength = 0;
                   SQLGetDiagRec(SQL_HANDLE_STMT, stmt, 1, sqlState, &nativeError, errorMsg, SQL_MAX_MESSAGE_LENGTH, &textLength);
                   throw gcnew Exception(msclr::interop::marshal_as<String^>(std::wstring(errorMsg)));
               }

               // Bind columns
               ret = SQLBindCol(stmt, 1, SQL_C_WCHAR, szTrainNumW, sizeof(szTrainNumW), &lenTrainNum);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Error binding column TrainNum.");
               ret = SQLBindCol(stmt, 2, SQL_C_SLONG, &iSpeed, 0, &lenSpeed);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Error binding column speed.");
               ret = SQLBindCol(stmt, 3, SQL_C_SLONG, &iDuration, 0, &lenDuration);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Error binding column duration.");
               ret = SQLBindCol(stmt, 4, SQL_C_SLONG, &iDistance, 0, &lenDistance);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Error binding column distance.");
               ret = SQLBindCol(stmt, 5, SQL_C_DOUBLE, &dRatee, 0, &lenRatee);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Error binding column Ratee.");
               ret = SQLBindCol(stmt, 6, SQL_C_SLONG, &iSumCustomers, 0, &lenSumCustomers);
               if (!SQL_SUCCEEDED(ret)) throw gcnew Exception("Error binding column sumofcustomers.");

               // Create DataTable to hold results
               DataTable^ trainTable = gcnew DataTable();
               trainTable->Columns->Add("TrainNum", String::typeid);
               trainTable->Columns->Add("Speed", Int32::typeid);
               trainTable->Columns->Add("Duration", Int32::typeid);
               trainTable->Columns->Add("Distance", Int32::typeid);
               trainTable->Columns->Add("Rate", Double::typeid);
               trainTable->Columns->Add("Customers", Int32::typeid);

               // Fetch data
               while (SQL_SUCCEEDED(SQLFetch(stmt))) {
                   DataRow^ row = trainTable->NewRow();

                   // Handle TrainNum
                   if (lenTrainNum != SQL_NULL_DATA && lenTrainNum < sizeof(szTrainNumW)) {
                       szTrainNumW[lenTrainNum / sizeof(SQLWCHAR)] = L'\0';
                       row["TrainNum"] = msclr::interop::marshal_as<String^>(std::wstring(szTrainNumW));
                   }
                   else if (lenTrainNum != SQL_NULL_DATA) {
                       szTrainNumW[(sizeof(szTrainNumW) / sizeof(SQLWCHAR)) - 1] = L'\0';
                       row["TrainNum"] = msclr::interop::marshal_as<String^>(std::wstring(szTrainNumW));
                       MessageBox::Show("Warning: TrainNum truncated.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                   }
                   else {
                       row["TrainNum"] = "";
                   }

                   // Handle other columns
                   row["Speed"] = lenSpeed != SQL_NULL_DATA ? iSpeed : 0;
                   row["Duration"] = lenDuration != SQL_NULL_DATA ? iDuration : 0;
                   row["Distance"] = lenDistance != SQL_NULL_DATA ? iDistance : 0;
                   row["Rate"] = lenRatee != SQL_NULL_DATA ? dRatee : 0.0;
                   row["Customers"] = lenSumCustomers != SQL_NULL_DATA ? iSumCustomers : 0;

                   trainTable->Rows->Add(row);
               }

               // Bind DataTable to DataGridView
               dataGridView->DataSource = trainTable;

               // Optional: Customize column headers
               dataGridView->Columns["TrainNum"]->HeaderText = "Train Number";
               dataGridView->Columns["Speed"]->HeaderText = "Speed (km/h)";
               dataGridView->Columns["Duration"]->HeaderText = "Duration (min)";
               dataGridView->Columns["Distance"]->HeaderText = "Distance (km)";
               dataGridView->Columns["Rate"]->HeaderText = "Rating";
               dataGridView->Columns["Customers"]->HeaderText = "Total Customers";
           }
           catch (Exception^ ex) {
               MessageBox::Show("Error fetching train data: " + ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
           }
           finally {
               // Cleanup
               if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
               if (dbc != SQL_NULL_HDBC) SQLDisconnect(dbc);
               if (dbc != SQL_NULL_HDBC) SQLFreeHandle(SQL_HANDLE_DBC, dbc);
               if (env != SQL_NULL_HENV) SQLFreeHandle(SQL_HANDLE_ENV, env);
           }
       }

private: System::Void button13_Click(System::Object^ sender, System::EventArgs^ e) {

    // Navigate to complaints panel
    pn_homepage->Controls->Clear();
    pn_homepage->Controls->Add(complaints);
    complaints->BringToFront();
    complaints->Show();
    pn_homepage->Show();
    pn_navbar->Show();

    // Clear and show dataGridView3
    dataGridView3->DataSource = nullptr;
    dataGridView3->Rows->Clear();
    dataGridView3->Columns->Clear();
    dataGridView3->Show();

    // Fetch and display train data
    FetchAndDisplayTrains(dataGridView3);
}






private: System::Void button14_Click(System::Object^ sender, System::EventArgs^ e) {

    Process::Start("C:\\Users\\3mr\\Desktop\\Shortening and Combining Prayers\\x64\\Debug\\Shortening and Combining Prayers.exe");
    //              C:\Users\3mr\Desktop\Shortening and Combining Prayers\x64\Debug


}
private: System::Void button15_Click(System::Object^ sender, System::EventArgs^ e) {
    Process::Start("C:\\Users\\3mr\\Desktop\\notificationss\\x64\\Debug\\notificationss.exe");
                    //C:\Users\3mr\Desktop\notificationss\x64\Debug
}
};
}