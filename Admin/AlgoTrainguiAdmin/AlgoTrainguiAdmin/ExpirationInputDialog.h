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
#include <cstdlib>
#include <cmath>
#include <queue>
#include <algorithm>
#include <stdexcept>
#include <map>
#include <unordered_map>
#include <cwchar>
#include <mutex>
#include <climits>  
#include <utility>   
#include <locale>            
#include <chrono>          
#include <ctime>          
#include <sstream>             
#include <thread>  
namespace AlgoTrainguiAdmin {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    /// <summary>   Marshal
    /// Summary for ExpirationInputDialog
    /// </summary>
    public ref class ExpirationInputDialog : public System::Windows::Forms::Form
    {
    public:
        ExpirationInputDialog(void)
        {
            InitializeComponent();
        }

        // Properties to store the input values
        property int Year {
            int get() { return Int32::Parse(yearTextBox->Text); }
        }
        property int Month {
            int get() { return Int32::Parse(monthTextBox->Text); }
        }
        property int Day {
            int get() { return Int32::Parse(dayTextBox->Text); }
        }
        property int Hour {
            int get() { return Int32::Parse(hourTextBox->Text); }
        }
        property int Minute {
            int get() { return Int32::Parse(minuteTextBox->Text); }
        }
        property int Second {
            int get() { return Int32::Parse(secondTextBox->Text); }
        }

    protected:
        ~ExpirationInputDialog()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::Windows::Forms::Label^ yearLabel;
        System::Windows::Forms::TextBox^ yearTextBox;
        System::Windows::Forms::Label^ monthLabel;
        System::Windows::Forms::TextBox^ monthTextBox;
        System::Windows::Forms::Label^ dayLabel;
        System::Windows::Forms::TextBox^ dayTextBox;
        System::Windows::Forms::Label^ hourLabel;
        System::Windows::Forms::TextBox^ hourTextBox;
        System::Windows::Forms::Label^ minuteLabel;
        System::Windows::Forms::TextBox^ minuteTextBox;
        System::Windows::Forms::Label^ secondLabel;
        System::Windows::Forms::TextBox^ secondTextBox;
        System::Windows::Forms::Button^ okButton;
        System::Windows::Forms::Button^ cancelButton;

        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->yearLabel = (gcnew System::Windows::Forms::Label());
            this->yearTextBox = (gcnew System::Windows::Forms::TextBox());
            this->monthLabel = (gcnew System::Windows::Forms::Label());
            this->monthTextBox = (gcnew System::Windows::Forms::TextBox());
            this->dayLabel = (gcnew System::Windows::Forms::Label());
            this->dayTextBox = (gcnew System::Windows::Forms::TextBox());
            this->hourLabel = (gcnew System::Windows::Forms::Label());
            this->hourTextBox = (gcnew System::Windows::Forms::TextBox());
            this->minuteLabel = (gcnew System::Windows::Forms::Label());
            this->minuteTextBox = (gcnew System::Windows::Forms::TextBox());
            this->secondLabel = (gcnew System::Windows::Forms::Label());
            this->secondTextBox = (gcnew System::Windows::Forms::TextBox());
            this->okButton = (gcnew System::Windows::Forms::Button());
            this->cancelButton = (gcnew System::Windows::Forms::Button());
            this->SuspendLayout();
            // 
            // yearLabel
            // 
            this->yearLabel->AutoSize = true;
            this->yearLabel->Location = System::Drawing::Point(20, 20);
            this->yearLabel->Name = L"yearLabel";
            this->yearLabel->Size = System::Drawing::Size(29, 13);
            this->yearLabel->TabIndex = 0;
            this->yearLabel->Text = L"Year:";
            // 
            // yearTextBox
            // 
            this->yearTextBox->Location = System::Drawing::Point(80, 17);
            this->yearTextBox->Name = L"yearTextBox";
            this->yearTextBox->Size = System::Drawing::Size(100, 20);
            this->yearTextBox->TabIndex = 1;
            this->yearTextBox->Text = L"2025";
            // 
            // monthLabel
            // 
            this->monthLabel->AutoSize = true;
            this->monthLabel->Location = System::Drawing::Point(20, 50);
            this->monthLabel->Name = L"monthLabel";
            this->monthLabel->Size = System::Drawing::Size(37, 13);
            this->monthLabel->TabIndex = 2;
            this->monthLabel->Text = L"Month:";
            // 
            // monthTextBox
            // 
            this->monthTextBox->Location = System::Drawing::Point(80, 47);
            this->monthTextBox->Name = L"monthTextBox";
            this->monthTextBox->Size = System::Drawing::Size(100, 20);
            this->monthTextBox->TabIndex = 3;
            this->monthTextBox->Text = L"1";
            // 
            // dayLabel
            // 
            this->dayLabel->AutoSize = true;
            this->dayLabel->Location = System::Drawing::Point(20, 80);
            this->dayLabel->Name = L"dayLabel";
            this->dayLabel->Size = System::Drawing::Size(26, 13);
            this->dayLabel->TabIndex = 4;
            this->dayLabel->Text = L"Day:";
            // 
            // dayTextBox
            // 
            this->dayTextBox->Location = System::Drawing::Point(80, 77);
            this->dayTextBox->Name = L"dayTextBox";
            this->dayTextBox->Size = System::Drawing::Size(100, 20);
            this->dayTextBox->TabIndex = 5;
            this->dayTextBox->Text = L"1";
            // 
            // hourLabel
            // 
            this->hourLabel->AutoSize = true;
            this->hourLabel->Location = System::Drawing::Point(20, 110);
            this->hourLabel->Name = L"hourLabel";
            this->hourLabel->Size = System::Drawing::Size(30, 13);
            this->hourLabel->TabIndex = 6;
            this->hourLabel->Text = L"Hour:";
            // 
            // hourTextBox
            // 
            this->hourTextBox->Location = System::Drawing::Point(80, 107);
            this->hourTextBox->Name = L"hourTextBox";
            this->hourTextBox->Size = System::Drawing::Size(100, 20);
            this->hourTextBox->TabIndex = 7;
            this->hourTextBox->Text = L"0";
            // 
            // minuteLabel
            // 
            this->minuteLabel->AutoSize = true;
            this->minuteLabel->Location = System::Drawing::Point(20, 140);
            this->minuteLabel->Name = L"minuteLabel";
            this->minuteLabel->Size = System::Drawing::Size(40, 13);
            this->minuteLabel->TabIndex = 8;
            this->minuteLabel->Text = L"Minute:";
            // 
            // minuteTextBox
            // 
            this->minuteTextBox->Location = System::Drawing::Point(80, 137);
            this->minuteTextBox->Name = L"minuteTextBox";
            this->minuteTextBox->Size = System::Drawing::Size(100, 20);
            this->minuteTextBox->TabIndex = 9;
            this->minuteTextBox->Text = L"0";
            // 
            // secondLabel
            // 
            this->secondLabel->AutoSize = true;
            this->secondLabel->Location = System::Drawing::Point(20, 170);
            this->secondLabel->Name = L"secondLabel";
            this->secondLabel->Size = System::Drawing::Size(43, 13);
            this->secondLabel->TabIndex = 10;
            this->secondLabel->Text = L"Second:";
            // 
            // secondTextBox
            // 
            this->secondTextBox->Location = System::Drawing::Point(80, 167);
            this->secondTextBox->Name = L"secondTextBox";
            this->secondTextBox->Size = System::Drawing::Size(100, 20);
            this->secondTextBox->TabIndex = 11;
            this->secondTextBox->Text = L"0";
            // 
            // okButton
            // 
            this->okButton->Location = System::Drawing::Point(20, 200);
            this->okButton->Name = L"okButton";
            this->okButton->Size = System::Drawing::Size(75, 23);
            this->okButton->TabIndex = 12;
            this->okButton->Text = L"OK";
            this->okButton->UseVisualStyleBackColor = true;
            this->okButton->Click += gcnew System::EventHandler(this, &ExpirationInputDialog::okButton_Click);
            // 
            // cancelButton
            // 
            this->cancelButton->Location = System::Drawing::Point(105, 200);
            this->cancelButton->Name = L"cancelButton";
            this->cancelButton->Size = System::Drawing::Size(75, 23);
            this->cancelButton->TabIndex = 13;
            this->cancelButton->Text = L"Cancel";
            this->cancelButton->UseVisualStyleBackColor = true;
            this->cancelButton->Click += gcnew System::EventHandler(this, &ExpirationInputDialog::cancelButton_Click);
            // 
            // ExpirationInputDialog
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(204, 231);
            this->Controls->Add(this->yearLabel);
            this->Controls->Add(this->yearTextBox);
            this->Controls->Add(this->monthLabel);
            this->Controls->Add(this->monthTextBox);
            this->Controls->Add(this->dayLabel);
            this->Controls->Add(this->dayTextBox);
            this->Controls->Add(this->hourLabel);
            this->Controls->Add(this->hourTextBox);
            this->Controls->Add(this->minuteLabel);
            this->Controls->Add(this->minuteTextBox);
            this->Controls->Add(this->secondLabel);
            this->Controls->Add(this->secondTextBox);
            this->Controls->Add(this->okButton);
            this->Controls->Add(this->cancelButton);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"ExpirationInputDialog";
            this->Text = L"Set QR Code Expiration Time";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

    private:
        System::Void okButton_Click(System::Object^ sender, System::EventArgs^ e) {
            try {
                // Validate inputs
                int year = Int32::Parse(yearTextBox->Text);
                int month = Int32::Parse(monthTextBox->Text);
                int day = Int32::Parse(dayTextBox->Text);
                int hour = Int32::Parse(hourTextBox->Text);
                int minute = Int32::Parse(minuteTextBox->Text);
                int second = Int32::Parse(secondTextBox->Text);

                if (year < 2025 || year > 2099) throw gcnew Exception("Year must be between 2025 and 2099.");
                if (month < 1 || month > 12) throw gcnew Exception("Month must be between 1 and 12.");
                if (day < 1 || day > 31) throw gcnew Exception("Day must be between 1 and 31.");
                if (hour < 0 || hour > 23) throw gcnew Exception("Hour must be between 0 and 23.");
                if (minute < 0 || minute > 59) throw gcnew Exception("Minute must be between 0 and 59.");
                if (second < 0 || second > 59) throw gcnew Exception("Second must be between 0 and 59.");

                this->DialogResult = System::Windows::Forms::DialogResult::OK;
                this->Close();
            }
            catch (Exception^ ex) {
                MessageBox::Show(ex->Message, "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        System::Void cancelButton_Click(System::Object^ sender, System::EventArgs^ e) {
            this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->Close();
        }
    };
}