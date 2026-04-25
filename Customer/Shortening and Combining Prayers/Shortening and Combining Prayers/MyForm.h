#pragma once

#include <string>
#include <unordered_map>
#include <cstdlib>
#include <msclr\marshal_cppstd.h>

namespace ShorteningandCombiningPrayers {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Windows::Forms::VisualStyles;

    // Function to get distance from Aswan
    int getDistanceFromAswan(System::String^ stationName) {
        std::string name = msclr::interop::marshal_as<std::string>(stationName);
        static const std::unordered_map<std::string, int> distances = {
            {"Aswan", 0}, {"Drau", 15}, {"Kom Ombo", 45}, {"Kalabsha", 65}, {"Edfu", 91},
            {"Al Sebaeia", 120}, {"Armant", 180}, {"Luxor", 211}, {"Al Bayadia", 220}, {"Qus", 240},
            {"Qena", 270}, {"Farshout", 290}, {"Abu Tesht", 305}, {"Nag Hammadi", 315}, {"Al Waqf", 325},
            {"Deshna", 335}, {"Gerga", 360}, {"Sohag", 375}, {"Tahta", 390}, {"Tama", 405},
            {"Assiut", 481}, {"Abnoub", 490}, {"Al Fath", 495}, {"Manfalut", 510}, {"Dairut", 525},
            {"Mallawi", 580}, {"Al Adwa", 600}, {"Minya", 643}, {"Matay", 660}, {"Beni Mazar", 675},
            {"Samalut", 690}, {"Maghagha", 705}, {"Beni Suef", 748}, {"Al Wasta", 770}, {"Fayoum", 800},
            {"Al Ayyat", 850}, {"Al Badrasheen", 870}, {"Giza", 926}, {"Cairo", 940}, {"Shubra El Kheima", 950},
            {"Qalyoub", 960}, {"Banha", 990}, {"Tukh", 1000}, {"Quesna", 1020}, {"Berkat El Sabaa", 1035},
            {"Tanta", 1080}, {"Kafr El Zayat", 1100}, {"Itay El Baroud", 1130}, {"Damanhour", 1160},
            {"Abu Hommos", 1190}, {"Kafr El Dawar", 1210}
        };
        auto it = distances.find(name);
        return it != distances.end() ? it->second : -1;
    }

    public ref class MyForm : public System::Windows::Forms::Form
    {
    public:
        MyForm(void)
        {
            InitializeComponent();
            PopulateComboBoxes();
            fadeTimer = gcnew System::Windows::Forms::Timer();
            fadeTimer->Interval = 50; // 50ms for smooth fade
            fadeTimer->Tick += gcnew System::EventHandler(this, &MyForm::FadeTimer_Tick);
            fadeOpacity = 0.0f;
        }

    protected:
        ~MyForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private: System::Windows::Forms::ComboBox^ comboBoxStart;
    private: System::Windows::Forms::ComboBox^ comboBoxEnd;
    private: System::Windows::Forms::Button^ buttonCalculate;
    private: System::Windows::Forms::Label^ labelResult;
    private: System::Windows::Forms::Label^ labelStart;
    private: System::Windows::Forms::Label^ labelEnd;
    private: System::Windows::Forms::Label^ labelTitle;
    private: System::Windows::Forms::Panel^ panelResult;
    private: System::Windows::Forms::ToolTip^ toolTip;
    private: System::Windows::Forms::Timer^ fadeTimer;
    private: float fadeOpacity;
    private: System::Drawing::Size originalButtonSize;
    private: System::Drawing::Size hoverButtonSize;

    private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
           void InitializeComponent(void)
           {
               this->components = (gcnew System::ComponentModel::Container());
               this->comboBoxStart = (gcnew System::Windows::Forms::ComboBox());
               this->comboBoxEnd = (gcnew System::Windows::Forms::ComboBox());
               this->buttonCalculate = (gcnew System::Windows::Forms::Button());
               this->labelResult = (gcnew System::Windows::Forms::Label());
               this->labelStart = (gcnew System::Windows::Forms::Label());
               this->labelEnd = (gcnew System::Windows::Forms::Label());
               this->labelTitle = (gcnew System::Windows::Forms::Label());
               this->panelResult = (gcnew System::Windows::Forms::Panel());
               this->toolTip = (gcnew System::Windows::Forms::ToolTip(this->components));
               this->panelResult->SuspendLayout();
               this->SuspendLayout();
               // 
               // comboBoxStart
               // 
               this->comboBoxStart->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(236), static_cast<System::Int32>(239), static_cast<System::Int32>(241));
               this->comboBoxStart->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
               this->comboBoxStart->FormattingEnabled = true;
               this->comboBoxStart->Location = System::Drawing::Point(75, 110);
               this->comboBoxStart->Name = L"comboBoxStart";
               this->comboBoxStart->Size = System::Drawing::Size(550, 33);
               this->comboBoxStart->TabIndex = 1;
               this->toolTip->SetToolTip(this->comboBoxStart, L"Select the starting train station for your journey.");
               this->comboBoxStart->MouseEnter += gcnew System::EventHandler(this, &MyForm::ComboBox_MouseEnter);
               this->comboBoxStart->MouseLeave += gcnew System::EventHandler(this, &MyForm::ComboBox_MouseLeave);
               // 
               // comboBoxEnd
               // 
               this->comboBoxEnd->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(236), static_cast<System::Int32>(239), static_cast<System::Int32>(241));
               this->comboBoxEnd->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
               this->comboBoxEnd->FormattingEnabled = true;
               this->comboBoxEnd->Location = System::Drawing::Point(75, 180);
               this->comboBoxEnd->Name = L"comboBoxEnd";
               this->comboBoxEnd->Size = System::Drawing::Size(550, 33);
               this->comboBoxEnd->TabIndex = 2;
               this->toolTip->SetToolTip(this->comboBoxEnd, L"Select the destination train station for your journey.");
               this->comboBoxEnd->MouseEnter += gcnew System::EventHandler(this, &MyForm::ComboBox_MouseEnter);
               this->comboBoxEnd->MouseLeave += gcnew System::EventHandler(this, &MyForm::ComboBox_MouseLeave);
               // 
               // buttonCalculate
               // 
               this->buttonCalculate->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(38), static_cast<System::Int32>(166), static_cast<System::Int32>(154));
               this->buttonCalculate->FlatAppearance->BorderSize = 0;
               this->buttonCalculate->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->buttonCalculate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
               this->buttonCalculate->ForeColor = System::Drawing::Color::White;
               this->buttonCalculate->Location = System::Drawing::Point(75, 230);
               this->buttonCalculate->Name = L"buttonCalculate";
               this->buttonCalculate->Size = System::Drawing::Size(550, 45);
               this->buttonCalculate->TabIndex = 3;
               this->buttonCalculate->Text = L"Calculate Prayer Concessions";
               this->buttonCalculate->UseVisualStyleBackColor = false;
               this->buttonCalculate->Click += gcnew System::EventHandler(this, &MyForm::buttonCalculate_Click);
               this->buttonCalculate->MouseEnter += gcnew System::EventHandler(this, &MyForm::buttonCalculate_MouseEnter);
               this->buttonCalculate->MouseLeave += gcnew System::EventHandler(this, &MyForm::buttonCalculate_MouseLeave);
               this->toolTip->SetToolTip(this->buttonCalculate, L"Calculate if you can shorten (Qasr) and combine (Jam') prayers based on journey distance.");
               // 
               // labelResult
               // 
               this->labelResult->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
               this->labelResult->ForeColor = System::Drawing::Color::White;
               this->labelResult->Location = System::Drawing::Point(10, 10);
               this->labelResult->Name = L"labelResult";
               this->labelResult->Size = System::Drawing::Size(530, 200);
               this->labelResult->TabIndex = 4;
               this->labelResult->Text = L"Select stations and click Calculate to see if Qasr and Jam' are permitted.";
               // 
               // labelStart
               // 
               this->labelStart->AutoSize = true;
               this->labelStart->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
               this->labelStart->ForeColor = System::Drawing::Color::White;
               this->labelStart->Location = System::Drawing::Point(75, 80);
               this->labelStart->Name = L"labelStart";
               this->labelStart->Size = System::Drawing::Size(100, 28);
               this->labelStart->TabIndex = 5;
               this->labelStart->Text = L"Start Station";
               // 
               // labelEnd
               // 
               this->labelEnd->AutoSize = true;
               this->labelEnd->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
               this->labelEnd->ForeColor = System::Drawing::Color::White;
               this->labelEnd->Location = System::Drawing::Point(75, 150);
               this->labelEnd->Name = L"labelEnd";
               this->labelEnd->Size = System::Drawing::Size(97, 28);
               this->labelEnd->TabIndex = 6;
               this->labelEnd->Text = L"End Station";
               // 
               // labelTitle
               // 
               this->labelTitle->AutoSize = true;
               this->labelTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
               this->labelTitle->ForeColor = System::Drawing::Color::White;
               this->labelTitle->Location = System::Drawing::Point(75, 20);
               this->labelTitle->Name = L"labelTitle";
               this->labelTitle->Size = System::Drawing::Size(300, 38);
               this->labelTitle->TabIndex = 0;
               this->labelTitle->Text = L"Shortening and Combining Prayers";
               this->toolTip->SetToolTip(this->labelTitle, L"Calculate prayer concessions for your train journey.");
               // 
               // panelResult
               // 
               this->panelResult->AutoScroll = true;
               this->panelResult->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(55), static_cast<System::Int32>(71), static_cast<System::Int32>(79));
               this->panelResult->Controls->Add(this->labelResult);
               this->panelResult->Location = System::Drawing::Point(75, 290);
               this->panelResult->Name = L"panelResult";
               this->panelResult->Size = System::Drawing::Size(550, 250);
               this->panelResult->TabIndex = 7;
               // 
               // MyForm
               // 
               this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
               this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
               this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(38), static_cast<System::Int32>(50), static_cast<System::Int32>(56));
               this->ClientSize = System::Drawing::Size(700, 600);
               this->Controls->Add(this->panelResult);
               this->Controls->Add(this->labelTitle);
               this->Controls->Add(this->labelEnd);
               this->Controls->Add(this->labelStart);
               this->Controls->Add(this->buttonCalculate);
               this->Controls->Add(this->comboBoxEnd);
               this->Controls->Add(this->comboBoxStart);
               this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
               this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
               this->Name = L"MyForm";
               this->Text = L"Prayer Concession Calculator";
               // Optional: Uncomment to set a form icon (requires .ico file)
               // this->Icon = gcnew System::Drawing::Icon(L"path_to_icon.ico");
               this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
               this->panelResult->ResumeLayout(false);
               this->ResumeLayout(false);
               this->PerformLayout();
               // Store original button size for animation
               this->originalButtonSize = System::Drawing::Size(550, 45);
               this->hoverButtonSize = System::Drawing::Size(560, 48);
           }
#pragma endregion

    private:
        void PopulateComboBoxes() {
            array<System::String^>^ stations = {
                L"Aswan", L"Drau", L"Kom Ombo", L"Kalabsha", L"Edfu", L"Al Sebaeia", L"Armant",
                L"Luxor", L"Al Bayadia", L"Qus", L"Qena", L"Farshout", L"Abu Tesht", L"Nag Hammadi",
                L"Al Waqf", L"Deshna", L"Gerga", L"Sohag", L"Tahta", L"Tama", L"Assiut", L"Abnoub",
                L"Al Fath", L"Manfalut", L"Dairut", L"Mallawi", L"Al Adwa", L"Minya", L"Matay",
                L"Beni Mazar", L"Samalut", L"Maghagha", L"Beni Suef", L"Al Wasta", L"Fayoum",
                L"Al Ayyat", L"Al Badrasheen", L"Giza", L"Cairo", L"Shubra El Kheima", L"Qalyoub",
                L"Banha", L"Tukh", L"Quesna", L"Berkat El Sabaa", L"Tanta", L"Kafr El Zayat",
                L"Itay El Baroud", L"Damanhour", L"Abu Hommos", L"Kafr El Dawar"
            };
            comboBoxStart->Items->AddRange(stations);
            comboBoxEnd->Items->AddRange(stations);
            comboBoxStart->SelectedIndex = 0;
            comboBoxEnd->SelectedIndex = 1;
        }

        System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ eventArgs) {
        }

        System::Void buttonCalculate_Click(System::Object^ sender, System::EventArgs^ eventArgs) {
            System::String^ start = comboBoxStart->SelectedItem ? comboBoxStart->SelectedItem->ToString() : "";
            System::String^ end = comboBoxEnd->SelectedItem ? comboBoxEnd->SelectedItem->ToString() : "";
            if (String::IsNullOrEmpty(start) || String::IsNullOrEmpty(end)) {
                labelResult->Text = L"Please select both start and end stations.";
                StartFadeIn();
                return;
            }
            if (start == end) {
                labelResult->Text = L"Start and end stations cannot be the same.";
                StartFadeIn();
                return;
            }
            int s = getDistanceFromAswan(start);
            int e = getDistanceFromAswan(end);
            if (s == -1 || e == -1) {
                labelResult->Text = L"Error: One or both stations are invalid.";
                StartFadeIn();
                return;
            }
            int distance = std::abs(s - e);
            if (distance >= 80) {
                labelResult->Text = String::Format(
                    L"Journey distance: {0} km\n\n"
                    L"Any distance of approximately eighty kilometers or more is considered a journey.\n"
                    L"The Dhuhr prayer is shortened to two rak’ahs, the Asr prayer to two rak’ahs, and the Isha prayer to two rak’ahs.\n"
                    L"It is permissible to combine the Dhuhr and Asr prayers (early or late),\n"
                    L"and likewise the Maghrib and Isha prayers (early at the time of Maghrib or late at the time of Isha).\n\n"
                    L"You can make Qasr and Jam'.", distance);
            }
            else {
                labelResult->Text = String::Format(
                    L"Journey distance: {0} km\n\n"
                    L"You cannot make Qasr and Jam' as the distance is less than 80 km.", distance);
            }
            StartFadeIn();
        }

        System::Void buttonCalculate_MouseEnter(System::Object^ sender, System::EventArgs^ eventArgs) {
            buttonCalculate->BackColor = System::Drawing::Color::FromArgb(77, 182, 172);
            buttonCalculate->Size = hoverButtonSize;
            buttonCalculate->Location = System::Drawing::Point(70, 228); // Adjust to keep centered
        }

        System::Void buttonCalculate_MouseLeave(System::Object^ sender, System::EventArgs^ eventArgs) {
            buttonCalculate->BackColor = System::Drawing::Color::FromArgb(38, 166, 154);
            buttonCalculate->Size = originalButtonSize;
            buttonCalculate->Location = System::Drawing::Point(75, 230);
        }

        System::Void ComboBox_MouseEnter(System::Object^ sender, System::EventArgs^ eventArgs) {
            ComboBox^ combo = safe_cast<ComboBox^>(sender);
            combo->FlatStyle = FlatStyle::Flat;
            combo->BackColor = System::Drawing::Color::FromArgb(224, 242, 241);
        }

        System::Void ComboBox_MouseLeave(System::Object^ sender, System::EventArgs^ eventArgs) {
            ComboBox^ combo = safe_cast<ComboBox^>(sender);
            combo->FlatStyle = FlatStyle::Standard;
            combo->BackColor = System::Drawing::Color::FromArgb(236, 239, 241);
        }

        void StartFadeIn() {
            fadeOpacity = 0.0f;
            labelResult->ForeColor = System::Drawing::Color::FromArgb(0, 255, 255, 255);
            fadeTimer->Start();
        }

        System::Void FadeTimer_Tick(System::Object^ sender, System::EventArgs^ eventArgs) {
            fadeOpacity += 0.1f;
            if (fadeOpacity >= 1.0f) {
                fadeOpacity = 1.0f;
                fadeTimer->Stop();
            }
            labelResult->ForeColor = System::Drawing::Color::FromArgb(static_cast<int>(fadeOpacity * 255), 255, 255, 255);
        }
    };
}