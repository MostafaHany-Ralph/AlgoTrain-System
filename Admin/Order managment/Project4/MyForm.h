#pragma once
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
#include <sstream>
#include <msclr/marshal_cppstd.h>
#include <msclr/marshal_cppstd.h>
using namespace msclr::interop;

namespace Project4 {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Data::SqlClient;

    // OrderNode class
    
    ref class OrderNode {
    public:
        int OrderID;
        String^ TrainNum;
        int Priority;
        String^ OrderType;
        int Capacity;
        OrderNode^ next;
        OrderNode(int id, String^ trainNum, int pri, String^ type, int cap)
            : OrderID(id), TrainNum(trainNum), Priority(pri), OrderType(type), Capacity(cap), next(nullptr) {
        }
    };
    // OrderLinkedList class
    ref class OrderLinkedList {
    private:
        OrderNode^ head;
    public:
        OrderLinkedList() : head(nullptr) {}
        ~OrderLinkedList() {
            OrderNode^ current = head;
            while (current != nullptr) {
                OrderNode^ next = current->next;
                delete current;
                current = next;
            }
        }
        bool isEmpty() {
            return head == nullptr;
        }
        void insertFirst(int id, String^ trainNum, int pri, String^ type, int cap) {
            OrderNode^ newNode = gcnew OrderNode(id, trainNum, pri, type, cap);
            newNode->next = head;
            head = newNode;
        }
        void display(DataGridView^ grid) {
            grid->Rows->Clear();
            if (isEmpty()) {
                MessageBox::Show("List is empty", "Information", MessageBoxButtons::OK, MessageBoxIcon::Information);
                return;
            }
            OrderNode^ current = head;
            while (current != nullptr) {
                grid->Rows->Add(current->OrderID, current->TrainNum, current->Priority, current->OrderType, current->Capacity);
                current = current->next;
            }
        }
        void deleteNode(int id) {
            if (isEmpty()) {
                MessageBox::Show("List is empty", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            if (head->OrderID == id) {
                OrderNode^ temp = head;
                head = head->next;
                delete temp;
                return;
            }
            OrderNode^ current = head;
            OrderNode^ prev = nullptr;
            while (current != nullptr && current->OrderID != id) {
                prev = current;
                current = current->next;
            }
            if (current == nullptr) {
                MessageBox::Show("Order ID " + id + " not found", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            prev->next = current->next;
            delete current;
        }
        int count() {
            int counter = 0;
            OrderNode^ current = head;
            while (current != nullptr) {
                counter++;
                current = current->next;
            }
            return counter;
        }
        bool search(int id) {
            OrderNode^ current = head;
            while (current != nullptr) {
                if (current->OrderID == id) {
                    return true;
                }
                current = current->next;
            }
            return false;
        }
        void insertBefore(int existingId, int newId, String^ trainNum, int pri, String^ type, int cap) {
            if (!search(existingId)) {
                MessageBox::Show("Order ID " + existingId + " not found", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            if (head->OrderID == existingId) {
                insertFirst(newId, trainNum, pri, type, cap);
                return;
            }
            OrderNode^ current = head;
            while (current->next != nullptr && current->next->OrderID != existingId) {
                current = current->next;
            }
            OrderNode^ newNode = gcnew OrderNode(newId, trainNum, pri, type, cap);
            newNode->next = current->next;
            current->next = newNode;
        }
        void insertAfter(int existingId, int newId, String^ trainNum, int pri, String^ type, int cap) {
            if (!search(existingId)) {
                MessageBox::Show("Order ID " + existingId + " not found", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            OrderNode^ current = head;
            while (current != nullptr && current->OrderID != existingId) {
                current = current->next;
            }
            OrderNode^ newNode = gcnew OrderNode(newId, trainNum, pri, type, cap);
            newNode->next = current->next;
            current->next = newNode;
        }
        void append(int id, String^ trainNum, int pri, String^ type, int cap) {
            OrderNode^ newNode = gcnew OrderNode(id, trainNum, pri, type, cap);
            if (isEmpty()) {
                head = newNode;
                return;
            }
            OrderNode^ current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        void deleteValue(int id) {
            deleteNode(id);
        }
    };

    /// <summary>
    /// Summary for MyForm
    /// </summary>
    public ref class MyForm : public System::Windows::Forms::Form
    {
    private:
        OrderLinkedList^ orderList;
        SqlConnection^ conn;
    private: System::Windows::Forms::Button^ btnDeleteValue;
           String^ selectedTrainNum;

    public:
        MyForm(void)
        {
            InitializeComponent();
            orderList = gcnew OrderLinkedList();
            String^ connString = "Server=Amr\\SQLEXPRESS;Database=AlgoTrain;Trusted_Connection=True;";
            conn = gcnew SqlConnection(connString);
            try {
                conn->Open();
            }
            catch (Exception^ ex) {
                MessageBox::Show("Failed to connect to database: " + ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

    protected:
        ~MyForm()
        {
            if (conn) {
                conn->Close();
                delete conn;
            }
        }

    private: System::Windows::Forms::Label^ lblOrderID;
    private: System::Windows::Forms::TextBox^ txtOrderID;
    private: System::Windows::Forms::Label^ lblTrainNum;
    private: System::Windows::Forms::TextBox^ txtTrainNum;
    private: System::Windows::Forms::Button^ btnShowTrainOrders;
    private: System::Windows::Forms::ListBox^ listBoxTrainOrders;
    private: System::Windows::Forms::Button^ btnInsertFront;

    private: System::Windows::Forms::Button^ btnDelete;
    private: System::Windows::Forms::Button^ btnCount;
    private: System::Windows::Forms::Button^ btnSearch;
    private: System::Windows::Forms::Button^ btnInsertBefore;
    private: System::Windows::Forms::Button^ btnInsertAfter;
    private: System::Windows::Forms::Button^ btnAppend;

    private: System::Windows::Forms::DataGridView^ dataGridViewOrders;
    private: System::Windows::Forms::Label^ lblExistingID;
    private: System::Windows::Forms::TextBox^ txtExistingID;

#pragma region Windows Form Designer generated code
           void InitializeComponent(void)
           {
               this->lblOrderID = (gcnew System::Windows::Forms::Label());
               this->txtOrderID = (gcnew System::Windows::Forms::TextBox());
               this->lblTrainNum = (gcnew System::Windows::Forms::Label());
               this->txtTrainNum = (gcnew System::Windows::Forms::TextBox());
               this->btnShowTrainOrders = (gcnew System::Windows::Forms::Button());
               this->listBoxTrainOrders = (gcnew System::Windows::Forms::ListBox());
               this->btnInsertFront = (gcnew System::Windows::Forms::Button());
               this->btnDelete = (gcnew System::Windows::Forms::Button());
               this->btnCount = (gcnew System::Windows::Forms::Button());
               this->btnSearch = (gcnew System::Windows::Forms::Button());
               this->btnInsertBefore = (gcnew System::Windows::Forms::Button());
               this->btnInsertAfter = (gcnew System::Windows::Forms::Button());
               this->btnAppend = (gcnew System::Windows::Forms::Button());
               this->dataGridViewOrders = (gcnew System::Windows::Forms::DataGridView());
               this->lblExistingID = (gcnew System::Windows::Forms::Label());
               this->txtExistingID = (gcnew System::Windows::Forms::TextBox());
               this->btnDeleteValue = (gcnew System::Windows::Forms::Button());
               (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewOrders))->BeginInit();
               this->SuspendLayout();
               // 
               // lblOrderID
               // 
               this->lblOrderID->AutoSize = true;
               this->lblOrderID->Location = System::Drawing::Point(12, 20);
               this->lblOrderID->Name = L"lblOrderID";
               this->lblOrderID->Size = System::Drawing::Size(60, 16);
               this->lblOrderID->TabIndex = 0;
               this->lblOrderID->Text = L"Order ID:";
               // 
               // txtOrderID
               // 
               this->txtOrderID->Location = System::Drawing::Point(106, 17);
               this->txtOrderID->Name = L"txtOrderID";
               this->txtOrderID->Size = System::Drawing::Size(236, 22);
               this->txtOrderID->TabIndex = 1;
               // 
               // lblTrainNum
               // 
               this->lblTrainNum->AutoSize = true;
               this->lblTrainNum->Location = System::Drawing::Point(12, 50);
               this->lblTrainNum->Name = L"lblTrainNum";
               this->lblTrainNum->Size = System::Drawing::Size(72, 16);
               this->lblTrainNum->TabIndex = 2;
               this->lblTrainNum->Text = L"Train Num:";
               // 
               // txtTrainNum
               // 
               this->txtTrainNum->Location = System::Drawing::Point(106, 47);
               this->txtTrainNum->Name = L"txtTrainNum";
               this->txtTrainNum->Size = System::Drawing::Size(236, 22);
               this->txtTrainNum->TabIndex = 3;
               // 
               // btnShowTrainOrders
               // 
               this->btnShowTrainOrders->Location = System::Drawing::Point(12, 80);
               this->btnShowTrainOrders->Name = L"btnShowTrainOrders";
               this->btnShowTrainOrders->Size = System::Drawing::Size(400, 30);
               this->btnShowTrainOrders->TabIndex = 4;
               this->btnShowTrainOrders->Text = L"Show Train Orders";
               this->btnShowTrainOrders->UseVisualStyleBackColor = true;
               this->btnShowTrainOrders->Click += gcnew System::EventHandler(this, &MyForm::btnShowTrainOrders_Click);
               // 
               // listBoxTrainOrders
               // 
               this->listBoxTrainOrders->FormattingEnabled = true;
               this->listBoxTrainOrders->ItemHeight = 16;
               this->listBoxTrainOrders->Location = System::Drawing::Point(12, 116);
               this->listBoxTrainOrders->Name = L"listBoxTrainOrders";
               this->listBoxTrainOrders->Size = System::Drawing::Size(400, 148);
               this->listBoxTrainOrders->TabIndex = 5;
               // 
               // btnInsertFront
               // 
               this->btnInsertFront->Location = System::Drawing::Point(12, 270);
               this->btnInsertFront->Name = L"btnInsertFront";
               this->btnInsertFront->Size = System::Drawing::Size(400, 30);
               this->btnInsertFront->TabIndex = 6;
               this->btnInsertFront->Text = L"Insert at Front";
               this->btnInsertFront->UseVisualStyleBackColor = true;
               this->btnInsertFront->Click += gcnew System::EventHandler(this, &MyForm::btnInsertFront_Click);
               // 
               // btnDelete
               // 
               this->btnDelete->Location = System::Drawing::Point(12, 309);
               this->btnDelete->Name = L"btnDelete";
               this->btnDelete->Size = System::Drawing::Size(400, 30);
               this->btnDelete->TabIndex = 8;
               this->btnDelete->Text = L"Delete Order";
               this->btnDelete->UseVisualStyleBackColor = true;
               this->btnDelete->Click += gcnew System::EventHandler(this, &MyForm::btnDelete_Click);
               // 
               // btnCount
               // 
               this->btnCount->Location = System::Drawing::Point(12, 351);
               this->btnCount->Name = L"btnCount";
               this->btnCount->Size = System::Drawing::Size(400, 30);
               this->btnCount->TabIndex = 9;
               this->btnCount->Text = L"Count Orders";
               this->btnCount->UseVisualStyleBackColor = true;
               this->btnCount->Click += gcnew System::EventHandler(this, &MyForm::btnCount_Click);
               // 
               // btnSearch
               // 
               this->btnSearch->Location = System::Drawing::Point(12, 392);
               this->btnSearch->Name = L"btnSearch";
               this->btnSearch->Size = System::Drawing::Size(400, 30);
               this->btnSearch->TabIndex = 10;
               this->btnSearch->Text = L"Search Order";
               this->btnSearch->UseVisualStyleBackColor = true;
               this->btnSearch->Click += gcnew System::EventHandler(this, &MyForm::btnSearch_Click);
               // 
               // btnInsertBefore
               // 
               this->btnInsertBefore->Location = System::Drawing::Point(12, 436);
               this->btnInsertBefore->Name = L"btnInsertBefore";
               this->btnInsertBefore->Size = System::Drawing::Size(400, 30);
               this->btnInsertBefore->TabIndex = 11;
               this->btnInsertBefore->Text = L"Insert Before";
               this->btnInsertBefore->UseVisualStyleBackColor = true;
               this->btnInsertBefore->Click += gcnew System::EventHandler(this, &MyForm::btnInsertBefore_Click);
               // 
               // btnInsertAfter
               // 
               this->btnInsertAfter->Location = System::Drawing::Point(12, 474);
               this->btnInsertAfter->Name = L"btnInsertAfter";
               this->btnInsertAfter->Size = System::Drawing::Size(400, 30);
               this->btnInsertAfter->TabIndex = 12;
               this->btnInsertAfter->Text = L"Insert After";
               this->btnInsertAfter->UseVisualStyleBackColor = true;
               this->btnInsertAfter->Click += gcnew System::EventHandler(this, &MyForm::btnInsertAfter_Click);
               // 
               // btnAppend
               // 
               this->btnAppend->Location = System::Drawing::Point(12, 517);
               this->btnAppend->Name = L"btnAppend";
               this->btnAppend->Size = System::Drawing::Size(400, 30);
               this->btnAppend->TabIndex = 13;
               this->btnAppend->Text = L"Append Order";
               this->btnAppend->UseVisualStyleBackColor = true;
               this->btnAppend->Click += gcnew System::EventHandler(this, &MyForm::btnAppend_Click);
               // 
               // dataGridViewOrders
               // 
               this->dataGridViewOrders->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
               this->dataGridViewOrders->Location = System::Drawing::Point(418, 17);
               this->dataGridViewOrders->Name = L"dataGridViewOrders";
               this->dataGridViewOrders->RowHeadersWidth = 51;
               this->dataGridViewOrders->Size = System::Drawing::Size(770, 571);
               this->dataGridViewOrders->TabIndex = 15;
               // 
               // lblExistingID
               // 
               this->lblExistingID->AutoSize = true;
               this->lblExistingID->Location = System::Drawing::Point(12, 604);
               this->lblExistingID->Name = L"lblExistingID";
               this->lblExistingID->Size = System::Drawing::Size(72, 16);
               this->lblExistingID->TabIndex = 16;
               this->lblExistingID->Text = L"Existing ID:";
               // 
               // txtExistingID
               // 
               this->txtExistingID->Location = System::Drawing::Point(106, 601);
               this->txtExistingID->Name = L"txtExistingID";
               this->txtExistingID->Size = System::Drawing::Size(207, 22);
               this->txtExistingID->TabIndex = 17;
               // 
               // btnDeleteValue
               // 
               this->btnDeleteValue->Location = System::Drawing::Point(12, 559);
               this->btnDeleteValue->Name = L"btnDeleteValue";
               this->btnDeleteValue->Size = System::Drawing::Size(400, 30);
               this->btnDeleteValue->TabIndex = 14;
               this->btnDeleteValue->Text = L"Delete by Value";
               this->btnDeleteValue->UseVisualStyleBackColor = true;
               this->btnDeleteValue->Click += gcnew System::EventHandler(this, &MyForm::btnDeleteValue_Click);
               // 
               // MyForm
               // 
               this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
               this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
               this->ClientSize = System::Drawing::Size(1200, 639);
               this->Controls->Add(this->txtExistingID);
               this->Controls->Add(this->lblExistingID);
               this->Controls->Add(this->dataGridViewOrders);
               this->Controls->Add(this->btnDeleteValue);
               this->Controls->Add(this->btnAppend);
               this->Controls->Add(this->btnInsertAfter);
               this->Controls->Add(this->btnInsertBefore);
               this->Controls->Add(this->btnSearch);
               this->Controls->Add(this->btnCount);
               this->Controls->Add(this->btnDelete);
               this->Controls->Add(this->btnInsertFront);
               this->Controls->Add(this->listBoxTrainOrders);
               this->Controls->Add(this->btnShowTrainOrders);
               this->Controls->Add(this->txtTrainNum);
               this->Controls->Add(this->lblTrainNum);
               this->Controls->Add(this->txtOrderID);
               this->Controls->Add(this->lblOrderID);
               this->Name = L"MyForm";
               this->Text = L"Admin Order Management";
               this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
               (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewOrders))->EndInit();
               this->ResumeLayout(false);
               this->PerformLayout();

           }
#pragma endregion

    private:
        bool getOrderDetails(int orderId, String^% trainNum, int% priority, String^% orderType, int% capacity) {
            try {
                SqlCommand^ cmd = gcnew SqlCommand("SELECT TrainNum, Priority, OrderType, Capacity FROM Orders WHERE OrderID = @OrderID", conn);
                cmd->Parameters->AddWithValue("@OrderID", orderId);
                SqlDataReader^ reader = cmd->ExecuteReader();
                if (reader->Read()) {
                    trainNum = reader->GetString(0);
                    priority = reader->GetInt32(1);
                    orderType = reader->GetString(2);
                    capacity = reader->GetInt32(3);
                    reader->Close();
                    return true;
                }
                reader->Close();
                return false;
            }
            catch (Exception^ ex) {
                MessageBox::Show("Database error: " + ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return false;
            }
        }

        bool checkOrderTrainNum(int orderId, String^ trainNum) {
            try {
                SqlCommand^ cmd = gcnew SqlCommand("SELECT TrainNum FROM Orders WHERE OrderID = @OrderID", conn);
                cmd->Parameters->AddWithValue("@OrderID", orderId);
                SqlDataReader^ reader = cmd->ExecuteReader();
                if (reader->Read()) {
                    String^ dbTrainNum = reader->GetString(0);
                    reader->Close();
                    return dbTrainNum == trainNum;
                }
                reader->Close();
                return false;
            }
            catch (Exception^ ex) {
                MessageBox::Show("Database error: " + ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return false;
            }
        }

        void populateTrainOrders(String^ trainNum) {
            listBoxTrainOrders->Items->Clear();
            try {
                SqlCommand^ cmd = gcnew SqlCommand("SELECT OrderID, TrainNum, Priority, OrderType, Capacity FROM Orders WHERE TrainNum = @TrainNum", conn);
                cmd->Parameters->AddWithValue("@TrainNum", trainNum);
                SqlDataReader^ reader = cmd->ExecuteReader();
                bool found = false;
                while (reader->Read()) {
                    int orderId = reader->GetInt32(0);
                    String^ trainNum = reader->GetString(1);
                    int priority = reader->GetInt32(2);
                    String^ orderType = reader->GetString(3);
                    int capacity = reader->GetInt32(4);
                    String^ orderInfo = "ID: " + orderId + ", Train: " + trainNum + ", Priority: " + priority + ", Type: " + orderType + ", Capacity: " + capacity;
                    listBoxTrainOrders->Items->Add(orderInfo);
                    found = true;
                }
                reader->Close();
                if (!found) {
                    MessageBox::Show("No orders found for Train Number: " + trainNum, "Information", MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
            }
            catch (Exception^ ex) {
                MessageBox::Show("Database error: " + ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
            dataGridViewOrders->Columns->Add("OrderID", "Order ID");
            dataGridViewOrders->Columns->Add("TrainNum", "Train Number");
            dataGridViewOrders->Columns->Add("Priority", "Priority");
            dataGridViewOrders->Columns->Add("OrderType", "Order Type");
            dataGridViewOrders->Columns->Add("Capacity", "Capacity");
        }

        System::Void btnShowTrainOrders_Click(System::Object^ sender, System::EventArgs^ e) {
            if (String::IsNullOrEmpty(txtTrainNum->Text)) {
                MessageBox::Show("Please enter a Train Number", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            selectedTrainNum = txtTrainNum->Text;
            populateTrainOrders(selectedTrainNum);
        }

        System::Void btnInsertFront_Click(System::Object^ sender, System::EventArgs^ e) {
            if (String::IsNullOrEmpty(selectedTrainNum)) {
                MessageBox::Show("Please select a Train Number and show its orders first", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            int id;
            if (!Int32::TryParse(txtOrderID->Text, id)) {
                MessageBox::Show("Please enter a valid Order ID", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (orderList->search(id)) {
                MessageBox::Show("Order ID already exists in list", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (!checkOrderTrainNum(id, selectedTrainNum)) {
                MessageBox::Show("Order ID " + id + " does not belong to Train Number: " + selectedTrainNum, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            String^ trainNum;
            int pri, cap;
            String^ type;
            if (getOrderDetails(id, trainNum, pri, type, cap)) {
                orderList->insertFirst(id, trainNum, pri, type, cap);
                MessageBox::Show("Order added to front", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
                orderList->display(dataGridViewOrders);
            }
            else {
                MessageBox::Show("Order ID not found in database", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        System::Void btnDisplay_Click(System::Object^ sender, System::EventArgs^ e) {
            orderList->display(dataGridViewOrders);
        }

        System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
            int id;
            if (!Int32::TryParse(txtOrderID->Text, id)) {
                MessageBox::Show("Please enter a valid Order ID", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            orderList->deleteNode(id);
            orderList->display(dataGridViewOrders);
        }

        System::Void btnCount_Click(System::Object^ sender, System::EventArgs^ e) {
            int count = orderList->count();
            MessageBox::Show("Orders in list: " + count, "Information", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
            int id;
            if (!Int32::TryParse(txtOrderID->Text, id)) {
                MessageBox::Show("Please enter a valid Order ID", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            bool found = orderList->search(id);
            MessageBox::Show(found ? "Found in list" : "Not found in list", "Information", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        System::Void btnInsertBefore_Click(System::Object^ sender, System::EventArgs^ e) {
            if (String::IsNullOrEmpty(selectedTrainNum)) {
                MessageBox::Show("Please select a Train Number and show its orders first", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            int existingId, newId;
            if (!Int32::TryParse(txtExistingID->Text, existingId) || !Int32::TryParse(txtOrderID->Text, newId)) {
                MessageBox::Show("Please enter valid Order IDs", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (orderList->search(newId)) {
                MessageBox::Show("New Order ID already exists in list", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (!checkOrderTrainNum(newId, selectedTrainNum)) {
                MessageBox::Show("New Order ID " + newId + " does not belong to Train Number: " + selectedTrainNum, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (!checkOrderTrainNum(existingId, selectedTrainNum)) {
                MessageBox::Show("Existing Order ID " + existingId + " does not belong to Train Number: " + selectedTrainNum, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            String^ trainNum;
            int pri, cap;
            String^ type;
            if (getOrderDetails(newId, trainNum, pri, type, cap)) {
                orderList->insertBefore(existingId, newId, trainNum, pri, type, cap);
                MessageBox::Show("Order inserted before " + existingId, "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
                orderList->display(dataGridViewOrders);
            }
            else {
                MessageBox::Show("New Order ID not found in database", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        System::Void btnInsertAfter_Click(System::Object^ sender, System::EventArgs^ e) {
            if (String::IsNullOrEmpty(selectedTrainNum)) {
                MessageBox::Show("Please select a Train Number and show its orders first", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            int existingId, newId;
            if (!Int32::TryParse(txtExistingID->Text, existingId) || !Int32::TryParse(txtOrderID->Text, newId)) {
                MessageBox::Show("Please enter valid Order IDs", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (orderList->search(newId)) {
                MessageBox::Show("New Order ID already exists in list", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (!checkOrderTrainNum(newId, selectedTrainNum)) {
                MessageBox::Show("New Order ID " + newId + " does not belong to Train Number: " + selectedTrainNum, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (!checkOrderTrainNum(existingId, selectedTrainNum)) {
                MessageBox::Show("Existing Order ID " + existingId + " does not belong to Train Number: " + selectedTrainNum, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            String^ trainNum;
            int pri, cap;
            String^ type;
            if (getOrderDetails(newId, trainNum, pri, type, cap)) {
                orderList->insertAfter(existingId, newId, trainNum, pri, type, cap);
                MessageBox::Show("Order inserted after " + existingId, "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
                orderList->display(dataGridViewOrders);
            }
            else {
                MessageBox::Show("New Order ID not found in database", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        System::Void btnAppend_Click(System::Object^ sender, System::EventArgs^ e) {
            if (String::IsNullOrEmpty(selectedTrainNum)) {
                MessageBox::Show("Please select a Train Number and show its orders first", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            int id;
            if (!Int32::TryParse(txtOrderID->Text, id)) {
                MessageBox::Show("Please enter a valid Order ID", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (orderList->search(id)) {
                MessageBox::Show("Order ID already exists in list", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (!checkOrderTrainNum(id, selectedTrainNum)) {
                MessageBox::Show("Order ID " + id + " does not belong to Train Number: " + selectedTrainNum, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            String^ trainNum;
            int pri, cap;
            String^ type;
            if (getOrderDetails(id, trainNum, pri, type, cap)) {
                orderList->append(id, trainNum, pri, type, cap);
                MessageBox::Show("Order appended to end", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
                orderList->display(dataGridViewOrders);
            }
            else {
                MessageBox::Show("Order ID not found in database", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        System::Void btnDeleteValue_Click(System::Object^ sender, System::EventArgs^ e) {
            int id;
            if (!Int32::TryParse(txtOrderID->Text, id)) {
                MessageBox::Show("Please enter a valid Order ID", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            orderList->deleteValue(id);
            orderList->display(dataGridViewOrders);
        }
    };
}