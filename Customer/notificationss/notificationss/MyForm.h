#pragma once

namespace notifications {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Data::SqlClient;

    // Notification class to hold message and priority
    ref class Notification {
    public:
        String^ message;
        int priority; // 3=High, 2=Normal, 1=Low

        Notification(String^ msg, int prio) : message(msg), priority(prio) {}
    };

    // NotificationStack class implemented as a managed ref class
    ref class NotificationStack {
    private:
        ref struct Node {
            Notification^ data;
            Node^ next;
            Node(Notification^ notificationData, Node^ nextNode) : data(notificationData), next(nextNode) {}
        };

        Node^ head;
        int count;

    public:
        NotificationStack() : head(nullptr), count(0) {}

        // Push operation
        void Push(Notification^ notificationData) {
            Node^ newNode = gcnew Node(notificationData, head);
            head = newNode;
            count++;
        }

        // Pop operation
        void Pop() {
            if (IsEmpty()) {
                throw gcnew System::InvalidOperationException("Stack underflow: cannot pop from empty stack.");
            }
            head = head->next;
            count--;
        }

        // Top operation
        Notification^ Top() {
            if (IsEmpty()) {
                throw gcnew System::InvalidOperationException("Stack empty: cannot get top element.");
            }
            return head->data;
        }

        // IsEmpty operation
        bool IsEmpty() {
            return head == nullptr;
        }

        // GetSize operation
        int GetSize() {
            return count;
        }
    };

    /// <summary>
    /// Summary for MyForm
    /// </summary>
    public ref class MyForm : public System::Windows::Forms::Form
    {
    private:
        System::Windows::Forms::ListBox^ notificationListBox;
        System::Windows::Forms::Label^ titleLabel;
        System::Windows::Forms::Button^ minimizeButton;
        System::Windows::Forms::Button^ closeButton;

    public:
        MyForm(void)
        {
            InitializeComponent();
            FetchNotifications();
        }

    protected:
        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        ~MyForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        /// <summary>
        /// Required designer variable.
        /// </summary>
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        void InitializeComponent(void)
        {
            this->notificationListBox = (gcnew System::Windows::Forms::ListBox());
            this->titleLabel = (gcnew System::Windows::Forms::Label());
            this->minimizeButton = (gcnew System::Windows::Forms::Button());
            this->closeButton = (gcnew System::Windows::Forms::Button());
            this->SuspendLayout();
            // 
            // titleLabel
            // 
            this->titleLabel->AutoSize = true;
            this->titleLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
            this->titleLabel->ForeColor = System::Drawing::Color::White;
            this->titleLabel->Location = System::Drawing::Point(12, 10);
            this->titleLabel->Name = L"titleLabel";
            this->titleLabel->Size = System::Drawing::Size(120, 25);
            this->titleLabel->TabIndex = 0;
            this->titleLabel->Text = L"Notifications";
            // 
            // minimizeButton
            // 
            this->minimizeButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->minimizeButton->FlatAppearance->BorderSize = 0;
            this->minimizeButton->BackColor = System::Drawing::Color::FromArgb(64, 64, 64);
            this->minimizeButton->ForeColor = System::Drawing::Color::White;
            this->minimizeButton->Location = System::Drawing::Point(510, 10);
            this->minimizeButton->Name = L"minimizeButton";
            this->minimizeButton->Size = System::Drawing::Size(30, 30);
            this->minimizeButton->TabIndex = 1;
            this->minimizeButton->Text = L"-";
            this->minimizeButton->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->minimizeButton->Click += gcnew System::EventHandler(this, &MyForm::minimizeButton_Click);
            // 
            // closeButton
            // 
            this->closeButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->closeButton->FlatAppearance->BorderSize = 0;
            this->closeButton->BackColor = System::Drawing::Color::FromArgb(64, 64, 64);
            this->closeButton->ForeColor = System::Drawing::Color::White;
            this->closeButton->Location = System::Drawing::Point(540, 10);
            this->closeButton->Name = L"closeButton";
            this->closeButton->Size = System::Drawing::Size(30, 30);
            this->closeButton->TabIndex = 2;
            this->closeButton->Text = L"×";
            this->closeButton->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->closeButton->Click += gcnew System::EventHandler(this, &MyForm::closeButton_Click);
            // 
            // notificationListBox
            // 
            this->notificationListBox->BackColor = System::Drawing::Color::FromArgb(30, 30, 30);
            this->notificationListBox->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->notificationListBox->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->notificationListBox->ForeColor = System::Drawing::Color::White;
            this->notificationListBox->FormattingEnabled = true;
            this->notificationListBox->ItemHeight = 25; // Increased to include 5px margin
            this->notificationListBox->Location = System::Drawing::Point(12, 50);
            this->notificationListBox->Name = L"notificationListBox";
            this->notificationListBox->Size = System::Drawing::Size(558, 400);
            this->notificationListBox->TabIndex = 3;
            this->notificationListBox->DrawMode = DrawMode::OwnerDrawFixed;
            this->notificationListBox->DrawItem += gcnew System::Windows::Forms::DrawItemEventHandler(this, &MyForm::notificationListBox_DrawItem);
            // 
            // MyForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(40, 40, 40);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->ClientSize = System::Drawing::Size(582, 462);
            this->Controls->Add(this->titleLabel);
            this->Controls->Add(this->minimizeButton);
            this->Controls->Add(this->closeButton);
            this->Controls->Add(this->notificationListBox);
            this->Name = L"MyForm";
            this->Text = L"Notification System";
            this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

    private:
        void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
        }

        // Custom minimize button click
        void minimizeButton_Click(System::Object^ sender, System::EventArgs^ e) {
            this->WindowState = FormWindowState::Minimized;
        }

        // Custom close button click
        void closeButton_Click(System::Object^ sender, System::EventArgs^ e) {
            this->Close();
        }

        // Custom draw for ListBox items to color-code based on priority with margin
        void notificationListBox_DrawItem(System::Object^ sender, DrawItemEventArgs^ e) {
            if (e->Index < 0) return;

            // Get the notification from the ListBox's Items
            Notification^ notification = safe_cast<Notification^>(notificationListBox->Items[e->Index]);

            // Determine the background color based on priority
            Color bgColor;
            switch (notification->priority) {
            case 3: // High
                bgColor = Color::FromArgb(200, 50, 50); // Darker red for dark theme
                break;
            case 2: // Medium
                bgColor = Color::FromArgb(200, 180, 50); // Muted yellow
                break;
            case 1: // Low
                bgColor = Color::FromArgb(50, 150, 50); // Muted green
                break;
            default:
                bgColor = Color::FromArgb(50, 50, 50); // Dark gray for "No notifications found"
                break;
            }

            // Define the bounds for the item, leaving a 5px margin at the bottom
            Rectangle itemBounds = Rectangle(e->Bounds.X, e->Bounds.Y, e->Bounds.Width, e->Bounds.Height - 5);

            // Draw the background for the item (excluding the margin)
            e->Graphics->FillRectangle(gcnew SolidBrush(bgColor), itemBounds);

            // Draw the text with padding
            String^ displayText = String::Format(" Priority: {0} | Message: {1} ",
                (notification->priority == 3 ? "High" : notification->priority == 2 ? "Medium" : "Low"),
                notification->message);
            e->Graphics->DrawString(displayText, e->Font, Brushes::White, itemBounds.X + 5, itemBounds.Y + 2);

            // Draw the focus rectangle if needed (adjusted for margin)
            e->DrawFocusRectangle();
        }

        // Function to fetch notifications and populate the ListBox
        void FetchNotifications() {
            String^ connString = "Server=Amr\\SQLEXPRESS;Database=AlgoTrain;Trusted_Connection=True;";
            SqlConnection^ conn = gcnew SqlConnection(connString);
            NotificationStack^ stack = gcnew NotificationStack();

            try {
                conn->Open();

                // Execute query
                String^ query = "SELECT Priority, Message FROM Notifications ORDER BY DateCreated DESC, NotificationID ASC";
                SqlCommand^ cmd = gcnew SqlCommand(query, conn);
                SqlDataReader^ reader = cmd->ExecuteReader();

                // Push notifications directly to stack
                while (reader->Read()) {
                    int priority = reader->GetInt32(0);
                    String^ message = reader->IsDBNull(1) ? "" : reader->GetString(1);

                    // Push each notification to the stack
                    stack->Push(gcnew Notification(message, priority));
                }

                // Populate ListBox (top of stack first, so newest notification at top)
                while (!stack->IsEmpty()) {
                    notificationListBox->Items->Add(stack->Top());
                    stack->Pop();
                }

                if (notificationListBox->Items->Count == 0) {
                    notificationListBox->Items->Add(gcnew Notification("No notifications found.", 0));
                }
            }
            catch (Exception^ ex) {
                MessageBox::Show("Database error: " + ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally {
                conn->Close();
            }
        }
    };
}