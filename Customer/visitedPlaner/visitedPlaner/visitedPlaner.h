#pragma once
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <sqltypes.h>
#include <msclr/marshal_cppstd.h>
#include <string>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <utility>

namespace todotest {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Collections::Generic;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Data::SqlClient;

    // Structure to hold station information
    private ref class StationInfo {
    public:
        String^ Name;
        DateTime ArrivalTime;
        int Done;
        StationInfo(String^ name, DateTime time, int done) {
            Name = name;
            ArrivalTime = time;
            Done = done;
        }
    };

    // PlaceStack class
    private ref class PlaceStack {
    private:
        array<StationInfo^>^ arr;
        int top;
        int capacity;
        DateTime journeyStartTime;

    public:
        PlaceStack(int c) {
            arr = gcnew array<StationInfo^>(c);
            capacity = c;
            top = -1;
            journeyStartTime = DateTime::Now;
        }

        void push(StationInfo^ station) {
            if (top == capacity - 1) {
                MessageBox::Show("History is full!");
                return;
            }
            arr[++top] = station;
        }

        StationInfo^ pop() {
            if (top == -1) {
                MessageBox::Show("No visited stations in history!");
                return nullptr;
            }
            return arr[top--];
        }

        array<StationInfo^>^ getStations() {
            array<StationInfo^>^ result = gcnew array<StationInfo^>(top + 1);
            for (int i = 0; i <= top; i++) {
                result[i] = arr[top - i];
            }
            return result;
        }

        bool isEmpty() {
            return top == -1;
        }

        DateTime getJourneyStartTime() {
            return journeyStartTime;
        }
    };

    // PlaceQueue class
    private ref class PlaceQueue {
    private:
        array<StationInfo^>^ arr;
        int front, size;
        int capacity;
        PlaceStack^ history;
        DateTime lastStationTime;
        array<StationInfo^>^ allStations;
        int allStationsCount;

    public:
        PlaceQueue(int c) {
            arr = gcnew array<StationInfo^>(c);
            capacity = c;
            size = 0;
            front = 0;
            history = gcnew PlaceStack(c);
            lastStationTime = DateTime::Now;
            allStations = gcnew array<StationInfo^>(c);
            allStationsCount = 0;
        }

        void addStation(StationInfo^ station) {
            if (allStationsCount == capacity) {
                MessageBox::Show("Station list is full!");
                return;
            }
            allStations[allStationsCount] = station;
            allStationsCount++;
            arr[size] = station;
            size++;
            if (size == 1) lastStationTime = station->ArrivalTime;
            else if (station->ArrivalTime > lastStationTime) lastStationTime = station->ArrivalTime;
        }

        StationInfo^ visitStation() {
            if (size == 0) {
                MessageBox::Show("No stations left to visit!");
                return nullptr;
            }
            StationInfo^ visited = arr[front];
            history->push(visited);
            front = (front + 1) % capacity;
            size--;
            if (size > 0) {
                lastStationTime = arr[front]->ArrivalTime;
                for (int i = 1; i < size; i++) {
                    int idx = (front + i) % capacity;
                    if (arr[idx]->ArrivalTime > lastStationTime) {
                        lastStationTime = arr[idx]->ArrivalTime;
                    }
                }
            }
            return visited;
        }

        array<StationInfo^>^ getToDoList() {
            array<StationInfo^>^ result = gcnew array<StationInfo^>(size);
            for (int i = 0; i < size; i++) {
                result[i] = arr[(front + i) % capacity];
            }
            return result;
        }

        array<StationInfo^>^ getAllStations() {
            array<StationInfo^>^ result = gcnew array<StationInfo^>(allStationsCount);
            for (int i = 0; i < allStationsCount; i++) {
                result[i] = allStations[i];
            }
            return result;
        }

        void filterStationsInRange(String^ startStation, String^ endStation) {
            if (String::IsNullOrEmpty(startStation) || String::IsNullOrEmpty(endStation)) {
                size = 0;
                front = 0;
                for (int i = 0; i < allStationsCount; i++) {
                    arr[i] = allStations[i];
                    size++;
                }
                if (size > 0) {
                    lastStationTime = arr[0]->ArrivalTime;
                    for (int i = 1; i < size; i++) {
                        if (arr[i]->ArrivalTime > lastStationTime) {
                            lastStationTime = arr[i]->ArrivalTime;
                        }
                    }
                }
                return;
            }

            System::Collections::Generic::List<StationInfo^>^ filtered = gcnew System::Collections::Generic::List<StationInfo^>();
            bool inRange = false;

            for (int i = 0; i < allStationsCount; i++) {
                StationInfo^ station = allStations[i];
                if (station->Name == startStation) {
                    inRange = true;
                }
                if (inRange) {
                    filtered->Add(station);
                }
                if (station->Name == endStation) {
                    break;
                }
            }

            size = 0;
            front = 0;
            for (int i = 0; i < filtered->Count; i++) {
                arr[i] = filtered[i];
                size++;
            }

            if (size > 0) {
                lastStationTime = arr[0]->ArrivalTime;
                for (int i = 1; i < size; i++) {
                    if (arr[i]->ArrivalTime > lastStationTime) {
                        lastStationTime = arr[i]->ArrivalTime;
                    }
                }
            }
        }

        array<StationInfo^>^ getStationsInRange(String^ startStation, String^ endStation) {
            return getToDoList();
        }

        array<StationInfo^>^ getHistory() {
            return history->getStations();
        }

        bool isEmpty() {
            return size == 0;
        }

        DateTime getLastStationTime() {
            return lastStationTime;
        }

        DateTime getJourneyStartTime() {
            return history->getJourneyStartTime();
        }

        void reset() {
            size = 0;
            front = 0;
            allStationsCount = 0;
            lastStationTime = DateTime::Now;
            history = gcnew PlaceStack(capacity);
            allStations = gcnew array<StationInfo^>(capacity);
            arr = gcnew array<StationInfo^>(capacity);
        }
    };

    // Main Form class
    public ref class todo : public System::Windows::Forms::Form {
    private:
        PlaceQueue^ stations;
        TextBox^ trainNumberBox;
        Button^ visitButton;
        Button^ viewStationsButton;
        ListBox^ todoListBox;
        ListBox^ historyListBox;
        Label^ trainLabel;
        Label^ startStationLabel;
        Label^ endStationLabel;
        ComboBox^ startStationComboBox;
        ComboBox^ endStationComboBox;

    public:
        todo(void) {
            stations = gcnew PlaceQueue(100);
            trainNumberBox = gcnew TextBox();
            visitButton = gcnew Button();
            viewStationsButton = gcnew Button();
            todoListBox = gcnew ListBox();
            historyListBox = gcnew ListBox();
            trainLabel = gcnew Label();
            startStationLabel = gcnew Label();
            endStationLabel = gcnew Label();
            startStationComboBox = gcnew ComboBox();
            endStationComboBox = gcnew ComboBox();

            InitializeComponent();

            this->Load += gcnew System::EventHandler(this, &todo::todo_Load);
            this->viewStationsButton->Click += gcnew System::EventHandler(this, &todo::viewStationsButton_Click);
            this->visitButton->Click += gcnew System::EventHandler(this, &todo::visitButton_Click);
            this->startStationComboBox->SelectedIndexChanged += gcnew System::EventHandler(this, &todo::stationComboBox_SelectedIndexChanged);
            this->endStationComboBox->SelectedIndexChanged += gcnew System::EventHandler(this, &todo::stationComboBox_SelectedIndexChanged);
        }

    protected:
        ~todo() {
            if (components) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void) {
            this->SuspendLayout();

            this->trainLabel->Location = System::Drawing::Point(12, 12);
            this->trainLabel->Size = System::Drawing::Size(100, 20);
            this->trainLabel->Text = "Train Number:";
            this->trainLabel->TabIndex = 0;

            this->trainNumberBox->Location = System::Drawing::Point(118, 12);
            this->trainNumberBox->Size = System::Drawing::Size(100, 20);
            this->trainNumberBox->TabIndex = 1;

            this->viewStationsButton->Location = System::Drawing::Point(224, 12);
            this->viewStationsButton->Size = System::Drawing::Size(100, 30);
            this->viewStationsButton->Text = "View Stations";
            this->viewStationsButton->TabIndex = 2;

            this->startStationLabel->Location = System::Drawing::Point(12, 48);
            this->startStationLabel->Size = System::Drawing::Size(100, 20);
            this->startStationLabel->Text = "Start Station:";
            this->startStationLabel->TabIndex = 3;

            this->startStationComboBox->Location = System::Drawing::Point(118, 48);
            this->startStationComboBox->Size = System::Drawing::Size(150, 21);
            this->startStationComboBox->DropDownStyle = ComboBoxStyle::DropDownList;
            this->startStationComboBox->TabIndex = 4;

            this->endStationLabel->Location = System::Drawing::Point(12, 74);
            this->endStationLabel->Size = System::Drawing::Size(100, 20);
            this->endStationLabel->Text = "End Station:";
            this->endStationLabel->TabIndex = 5;

            this->endStationComboBox->Location = System::Drawing::Point(118, 74);
            this->endStationComboBox->Size = System::Drawing::Size(150, 21);
            this->endStationComboBox->DropDownStyle = ComboBoxStyle::DropDownList;
            this->endStationComboBox->TabIndex = 6;

            this->visitButton->Location = System::Drawing::Point(12, 100);
            this->visitButton->Size = System::Drawing::Size(100, 30);
            this->visitButton->Text = "Visit Station";
            this->visitButton->TabIndex = 7;

            this->todoListBox->Location = System::Drawing::Point(12, 136);
            this->todoListBox->Size = System::Drawing::Size(412, 120);
            this->todoListBox->TabIndex = 8;

            this->historyListBox->Location = System::Drawing::Point(12, 262);
            this->historyListBox->Size = System::Drawing::Size(412, 120);
            this->historyListBox->TabIndex = 9;

            this->AutoScaleDimensions = System::Drawing::SizeF(8.0F, 16.0F);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(440, 420);
            this->Controls->Add(this->trainLabel);
            this->Controls->Add(this->trainNumberBox);
            this->Controls->Add(this->viewStationsButton);
            this->Controls->Add(this->startStationLabel);
            this->Controls->Add(this->startStationComboBox);
            this->Controls->Add(this->endStationLabel);
            this->Controls->Add(this->endStationComboBox);
            this->Controls->Add(this->visitButton);
            this->Controls->Add(this->todoListBox);
            this->Controls->Add(this->historyListBox);
            this->Name = L"todo";
            this->Text = L"Visited Planner";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

    private:
        System::Void todo_Load(System::Object^ sender, System::EventArgs^ e) {
            updateDisplay();
        }

        System::Void viewStationsButton_Click(System::Object^ sender, System::EventArgs^ e) {
            if (!String::IsNullOrEmpty(trainNumberBox->Text)) {
                fetchStations(trainNumberBox->Text);
                updateDisplay();
            }
            else {
                MessageBox::Show("Please enter a train number!");
            }
        }

        System::Void visitButton_Click(System::Object^ sender, System::EventArgs^ e) {
            stations->visitStation();
            updateDisplay();
        }

        System::Void stationComboBox_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
            String^ startStation = startStationComboBox->SelectedItem != nullptr ? startStationComboBox->SelectedItem->ToString() : nullptr;
            String^ endStation = endStationComboBox->SelectedItem != nullptr ? endStationComboBox->SelectedItem->ToString() : nullptr;
            stations->filterStationsInRange(startStation, endStation);
            updateDisplay();
        }

        void fetchStations(String^ trainNum) {
            try {
                String^ connString = "Data Source=Amr\\SQLEXPRESS;Initial Catalog=AlgoTrain;Integrated Security=True";
                SqlConnection^ conn = gcnew SqlConnection(connString);
                conn->Open();

                String^ query = "SELECT Station, Time, Done FROM Trains WHERE TrainNum = @TrainNum ORDER BY Done";
                SqlCommand^ cmd = gcnew SqlCommand(query, conn);
                cmd->Parameters->AddWithValue("@TrainNum", trainNum);

                SqlDataReader^ reader = cmd->ExecuteReader();
                stations->reset();

                startStationComboBox->Items->Clear();
                endStationComboBox->Items->Clear();

                while (reader->Read()) {
                    String^ stationName = reader->GetString(0);
                    DateTime arrivalTime;
                    int done;

                    if (!reader->IsDBNull(1)) {
                        String^ timeString = reader->GetValue(1)->ToString();
                        try {
                            DateTime today = DateTime::Today;
                            TimeSpan timeOfDay;
                            if (TimeSpan::TryParse(timeString, timeOfDay)) {
                                arrivalTime = today.Add(timeOfDay);
                            }
                            else {
                                arrivalTime = DateTime::Parse(timeString);
                            }
                        }
                        catch (Exception^ parseEx) {
                            MessageBox::Show("Error parsing time for station " + stationName + ": " + parseEx->Message);
                            continue;
                        }
                    }
                    else {
                        arrivalTime = DateTime::Now;
                    }

                    if (!reader->IsDBNull(2)) {
                        done = reader->GetInt32(2);
                    }
                    else {
                        done = 0;
                    }

                    stations->addStation(gcnew StationInfo(stationName, arrivalTime, done));
                    startStationComboBox->Items->Add(stationName);
                    endStationComboBox->Items->Add(stationName);
                }

                reader->Close();
                conn->Close();

                if (stations->isEmpty()) {
                    MessageBox::Show("No stations found for train number: " + trainNum);
                }
            }
            catch (Exception^ ex) {
                MessageBox::Show("Error fetching stations: " + ex->Message);
            }
        }

        System::Void updateDisplay() {
            todoListBox->Items->Clear();
            String^ startStation = startStationComboBox->SelectedItem != nullptr ? startStationComboBox->SelectedItem->ToString() : nullptr;
            String^ endStation = endStationComboBox->SelectedItem != nullptr ? endStationComboBox->SelectedItem->ToString() : nullptr;
            array<StationInfo^>^ todoItems = stations->getStationsInRange(startStation, endStation);

            if (todoItems->Length > 0) {
                todoListBox->Items->Add("Stations To Visit:");
                DateTime lastStationTime = stations->getLastStationTime();
                for each (StationInfo ^ item in todoItems) {
                    TimeSpan remainingToLast = lastStationTime - item->ArrivalTime;
                    if (remainingToLast < TimeSpan::Zero) remainingToLast = TimeSpan::Zero;
                    String^ info = String::Format("  {0} (Arrival: {1}, Remaining to Last: {2:hh\\:mm})",
                        item->Name,
                        item->ArrivalTime.ToString("HH:mm"),
                        remainingToLast);
                    todoListBox->Items->Add(info);
                }
            }
            else {
                todoListBox->Items->Add("No stations in the selected range or no train selected!");
            }

            historyListBox->Items->Clear();
            array<StationInfo^>^ historyItems = stations->getHistory();
            if (historyItems->Length > 0) {
                historyListBox->Items->Add("Visited Stations (Last Visited First):");
                for each (StationInfo ^ item in historyItems) {
                    String^ info = String::Format("  {0} (Arrival: {1})",
                        item->Name,
                        item->ArrivalTime.ToString("HH:mm"));
                    historyListBox->Items->Add(info);
                }
            }
            else {
                historyListBox->Items->Add("No visited stations yet!");
            }
        }
    };
}