// AdminDashboardHelpers.cpp
#include "AdminDashboard.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <chrono>
#include <thread>
#include <mutex>
#include <random>
#include <sqltypes.h>
#include <msclr/marshal_cppstd.h>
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
#include <stdexcept>


// Use this for everything previously in your header   DELETE FROM Customers   finalizeTrainBookings
namespace AlgoTrainguiAdmin {
    std::recursive_mutex dbMutex;

    struct OrderInfo {
        int customerId;
        int priority;
        int capacity;
        bool operator<(const OrderInfo& other) const {
            return priority < other.priority;
        }
    };

    void show_error(SQLHANDLE handle, SQLSMALLINT type) {
        SQLINTEGER i = 0;
        SQLINTEGER native;
        SQLWCHAR state[7];
        SQLWCHAR text[256];
        SQLSMALLINT len;
        SQLRETURN ret;
        do {
            ret = SQLGetDiagRec(type, handle, ++i, state, &native, text, sizeof(text), &len);
            if (SQL_SUCCEEDED(ret)) {
                MessageBox::Show(gcnew String(text));
            }
        } while (ret == SQL_SUCCESS);
    }


    // Define finalizeTrainBookings
    void finalizeTrainBookings(SQLHDBC dbc, const std::wstring& trainNumW) {
        SQLHSTMT stmt = SQL_NULL_HSTMT;
        SQLRETURN ret;
        int trainCapacity = 0;
        SQLLEN indTrainCapacity;

        // Convert trainNum from wstring to integer
        SQLINTEGER trainNum;
        try {
            trainNum = std::stoi(trainNumW);
        }
        catch (const std::exception& e) {
            std::wcerr << L"Error converting TrainNum to integer: " << e.what() << std::endl;
            return;
        }

        std::wcout << L"Starting booking finalization for Train: " << trainNum << std::endl;

        // Step 1: Get the capacity of the specified train
        try {
            std::wstring capacityQuery = L"SELECT capacity FROM TrainNum WHERE TrainNum = ?";

            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
            if (!SQL_SUCCEEDED(ret)) throw std::runtime_error("Failed to allocate statement handle for train capacity query.");

            ret = SQLPrepare(stmt, (SQLWCHAR*)capacityQuery.c_str(), SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to prepare train capacity query.");
            }

            // Bind TrainNum as an integer
            SQLLEN paramLen = sizeof(SQLINTEGER);
            ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &trainNum, 0, &paramLen); // Fixed typo: ¶mLen -> paramLen
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to bind TrainNum parameter for capacity query.");
            }

            ret = SQLExecute(stmt);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to execute train capacity query.");
            }

            ret = SQLFetch(stmt);
            if (SQL_SUCCEEDED(ret)) {
                ret = SQLGetData(stmt, 1, SQL_C_LONG, &trainCapacity, 0, &indTrainCapacity);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    throw std::runtime_error("Failed to get data for train capacity.");
                }
                if (indTrainCapacity == SQL_NULL_DATA) {
                    throw std::runtime_error("Train capacity is NULL.");
                }
                std::wcout << L"Train capacity retrieved: " << trainCapacity << std::endl;
            }
            else if (ret == SQL_NO_DATA) {
                std::wcerr << L"Train with TrainNum '" << trainNum << L"' not found." << std::endl;
                SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                return;
            }
            else {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to fetch train capacity.");
            }

            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            stmt = SQL_NULL_HSTMT;

            if (trainCapacity <= 0) {
                std::wcout << L"Train capacity is zero or less. No bookings will be finalized." << std::endl;
                return;
            }
        }
        catch (const std::runtime_error& e) {
            std::wcerr << L"Error retrieving train capacity: " << e.what() << std::endl;
            if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        // Step 2: Fetch all orders for this train, ordered by Priority (DESC) and OrderID (ASC)
        std::vector<OrderInfo> orders;
        try {
            std::wstring ordersQuery = L"SELECT CustomerID, Priority, Capacity FROM Orders WHERE TrainNum = ? ORDER BY Priority DESC, OrderID ASC";

            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
            if (!SQL_SUCCEEDED(ret)) throw std::runtime_error("Failed to allocate statement handle for orders query.");

            ret = SQLPrepare(stmt, (SQLWCHAR*)ordersQuery.c_str(), SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to prepare orders query.");
            }

            // Bind TrainNum as an integer
            SQLLEN paramLen = sizeof(SQLINTEGER);
            ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &trainNum, 0, &paramLen); // Fixed typo: ¶mLen -> paramLen
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to bind TrainNum parameter for orders query.");
            }

            ret = SQLExecute(stmt);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to execute orders query.");
            }

            int customerId, priority, orderCapacity;
            SQLLEN indCustomerId, indPriority, indCapacity;
            while (SQL_SUCCEEDED(SQLFetch(stmt))) {
                ret = SQLGetData(stmt, 1, SQL_C_LONG, &customerId, 0, &indCustomerId);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    throw std::runtime_error("Failed to get CustomerID data.");
                }
                if (indCustomerId == SQL_NULL_DATA) {
                    throw std::runtime_error("CustomerID is NULL.");
                }

                ret = SQLGetData(stmt, 2, SQL_C_LONG, &priority, 0, &indPriority);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    throw std::runtime_error("Failed to get Priority data.");
                }
                if (indPriority == SQL_NULL_DATA) {
                    throw std::runtime_error("Priority is NULL.");
                }

                ret = SQLGetData(stmt, 3, SQL_C_LONG, &orderCapacity, 0, &indCapacity);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    throw std::runtime_error("Failed to get Capacity data.");
                }
                if (indCapacity == SQL_NULL_DATA) {
                    throw std::runtime_error("Order Capacity is NULL.");
                }

                orders.push_back({ customerId, priority, orderCapacity });
                std::wcout << L"Fetched Order: CustomerID=" << customerId << L", Priority=" << priority << L", Capacity=" << orderCapacity << std::endl;
            }

            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            stmt = SQL_NULL_HSTMT;
        }
        catch (const std::runtime_error& e) {
            std::wcerr << L"Error retrieving orders: " << e.what() << std::endl;
            if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        if (orders.empty()) {
            std::wcout << L"No pending orders found for this train." << std::endl;
            return;
        }

        // Step 3: Process orders from the vector and select customers
        std::vector<int> customersToUpdate;
        int currentUsedCapacity = 0;

        std::wcout << L"Processing orders based on priority and capacity..." << std::endl;
        for (const auto& currentOrder : orders) {
            if (currentUsedCapacity >= trainCapacity) {
                std::wcout << L"Train capacity reached. Stopping order processing." << std::endl;
                break;
            }

            std::wcout << L"Considering Order: CustomerID=" << currentOrder.customerId
                << L", Priority=" << currentOrder.priority
                << L", Capacity=" << currentOrder.capacity
                << L". Current Train Usage: " << currentUsedCapacity << L"/" << trainCapacity << std::endl;

            if (currentUsedCapacity + currentOrder.capacity <= trainCapacity) {
                currentUsedCapacity += currentOrder.capacity;
                customersToUpdate.push_back(currentOrder.customerId); // Allow duplicates
                std::wcout << L"  -> ACCEPTED. New Train Usage: " << currentUsedCapacity << L"/" << trainCapacity << std::endl;
            }
            else {
                std::wcout << L"  -> REJECTED (Exceeds capacity)." << std::endl;
            }
        }
        std::wcout << L"Finished processing orders. Total customers selected: " << customersToUpdate.size() << std::endl;

        // Step 4: Update the 'done' status for selected customers
        if (customersToUpdate.empty()) {
            std::wcout << L"No customers were selected to update." << std::endl;
            return;
        }

        try {
            std::wstring updateQuery = L"UPDATE Customers SET done = 1 WHERE CustomerID = ?";

            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
            if (!SQL_SUCCEEDED(ret)) throw std::runtime_error("Failed to allocate statement handle for customer update.");

            ret = SQLPrepare(stmt, (SQLWCHAR*)updateQuery.c_str(), SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to prepare customer update query.");
            }

            for (int customerId : customersToUpdate) {
                std::wcout << L"Updating CustomerID: " << customerId << L" -> done = 1" << std::endl;

                SQLLEN paramLen = sizeof(SQLINTEGER);
                ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &customerId, 0, &paramLen); // Fixed typo: ¶mLen -> paramLen
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    std::wcerr << L"Failed to bind CustomerID " << customerId << L" for update. Skipping this customer." << std::endl;
                    continue;
                }

                ret = SQLExecute(stmt);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    std::wcerr << L"Failed to execute update for CustomerID: " << customerId << std::endl;
                }
            }

            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            std::wcout << L"Customer status updates complete." << std::endl;
        }
        catch (const std::runtime_error& e) {
            std::wcerr << L"Error updating customer status: " << e.what() << std::endl;
            if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        }
    }

   
    
    /*
    void finalizeTrainBookings(SQLHDBC dbc, const std::wstring& trainNumW) {
        SQLHSTMT stmt;
        SQLRETURN ret;

        // Step 1: Fetch the train's capacity
        ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
        if (!SQL_SUCCEEDED(ret)) return;

        std::wstring trainQuery = L"SELECT Capacity FROM TrainNum WHERE TrainNum = ?";
        ret = SQLPrepare(stmt, (SQLWCHAR*)trainQuery.c_str(), SQL_NTS);
        if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }

        SQLLEN trainNumLen = trainNumW.length() * sizeof(SQLWCHAR);
        ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, trainNumW.length(), 0, (SQLPOINTER)trainNumW.c_str(), 0, &trainNumLen);
        if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }

        ret = SQLExecute(stmt);
        if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }

        SQLINTEGER trainCapacity = 0;
        if (SQL_SUCCEEDED(SQLFetch(stmt))) {
            SQLGetData(stmt, 1, SQL_C_LONG, &trainCapacity, 0, NULL);
        }
        else {
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }
        SQLFreeHandle(SQL_HANDLE_STMT, stmt);

        // Step 2: Fetch all orders for this TrainNum
        ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
        if (!SQL_SUCCEEDED(ret)) return;

        std::wstring ordersQuery = L"SELECT CustomerID, Capacity FROM Orders WHERE TrainNum = ? ORDER BY Priority DESC, OrderID ASC";
        ret = SQLPrepare(stmt, (SQLWCHAR*)ordersQuery.c_str(), SQL_NTS);
        if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }

        ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, trainNumW.length(), 0, (SQLPOINTER)trainNumW.c_str(), 0, &trainNumLen);
        if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }

        ret = SQLExecute(stmt);
        if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }

        // Step 3: Calculate total capacity and collect CustomerIDs to finalize
        SQLINTEGER totalCapacity = 0;
        std::vector<SQLINTEGER> customersToFinalize;
        SQLINTEGER customerId, capacity;

        while (SQL_SUCCEEDED(SQLFetch(stmt))) {
            SQLGetData(stmt, 1, SQL_C_LONG, &customerId, 0, NULL);
            SQLGetData(stmt, 2, SQL_C_LONG, &capacity, 0, NULL);

            if (totalCapacity + capacity <= trainCapacity) {
                totalCapacity += capacity;
                // Add CustomerID only if not already in the list (avoid duplicates)
                if (std::find(customersToFinalize.begin(), customersToFinalize.end(), customerId) == customersToFinalize.end()) {
                    customersToFinalize.push_back(customerId);
                }
            }
        }
        SQLFreeHandle(SQL_HANDLE_STMT, stmt);

        // Step 4: Update Customers table to set done = 1 for selected customers
        if (!customersToFinalize.empty()) {
            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
            if (!SQL_SUCCEEDED(ret)) return;

            std::wstring updateQuery = L"UPDATE Customers SET done = 1 WHERE CustomerID IN (";
            for (size_t i = 0; i < customersToFinalize.size(); ++i) {
                updateQuery += (i == 0 ? L"?" : L",?");
            }
            updateQuery += L")";

            ret = SQLPrepare(stmt, (SQLWCHAR*)updateQuery.c_str(), SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }

            for (size_t i = 0; i < customersToFinalize.size(); ++i) {
                SQLLEN paramLen = sizeof(SQLINTEGER);
                ret = SQLBindParameter(stmt, static_cast<SQLUSMALLINT>(i + 1), SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &customersToFinalize[i], 0, &paramLen);
                if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }
            }

            ret = SQLExecute(stmt);
            if (!SQL_SUCCEEDED(ret)) { SQLFreeHandle(SQL_HANDLE_STMT, stmt); return; }

            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        }
    }
   */

    /*
    void finalizeTrainBookings(SQLHDBC dbc, const std::wstring& trainNumW) {
        SQLHSTMT stmt = SQL_NULL_HSTMT;
        SQLRETURN ret;
        SQLINTEGER trainCapacity = 0;
        SQLLEN indTrainCapacity;

        // Convert trainNum from wstring to integer
        SQLINTEGER trainNum;
        try {
            trainNum = std::stoi(trainNumW);
        }
        catch (const std::exception& e) {
            std::wcerr << L"Error converting TrainNum to integer: " << e.what() << std::endl;
            return;
        }

        std::wcout << L"Starting booking finalization for Train: " << trainNum << std::endl;

        // Step 1: Get train capacity
        try {
            std::wstring capacityQuery = L"SELECT Capacity FROM TrainNum WHERE TrainNum = ?";

            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
            if (!SQL_SUCCEEDED(ret)) throw std::runtime_error("Failed to allocate statement handle for capacity query.");

            ret = SQLPrepare(stmt, (SQLWCHAR*)capacityQuery.c_str(), SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to prepare capacity query.");
            }

            // Bind TrainNum as an integer
            SQLLEN paramLen = sizeof(SQLINTEGER);
            ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &trainNum, 0, &paramLen);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to bind TrainNum parameter for capacity query.");
            }

            ret = SQLExecute(stmt);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to execute capacity query.");
            }

            ret = SQLFetch(stmt);
            if (SQL_SUCCEEDED(ret)) {
                ret = SQLGetData(stmt, 1, SQL_C_LONG, &trainCapacity, 0, &indTrainCapacity);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    throw std::runtime_error("Failed to get train capacity data.");
                }
                if (indTrainCapacity == SQL_NULL_DATA) {
                    throw std::runtime_error("Train capacity is NULL.");
                }
                std::wcout << L"Train capacity retrieved: " << trainCapacity << std::endl;
            }
            else if (ret == SQL_NO_DATA) {
                std::wcerr << L"Train with TrainNum '" << trainNum << L"' not found." << std::endl;
                SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                return;
            }
            else {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to fetch train capacity.");
            }

            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            stmt = SQL_NULL_HSTMT;

            if (trainCapacity <= 0) {
                std::wcout << L"Train capacity is zero or less. No bookings will be finalized." << std::endl;
                return;
            }
        }
        catch (const std::runtime_error& e) {
            std::wcerr << L"Error retrieving train capacity: " << e.what() << std::endl;
            if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        // Step 2: Fetch orders
        struct OrderInfo {
            SQLINTEGER customerId, capacity;
        };
        std::vector<OrderInfo> orders;
        try {
            std::wstring ordersQuery = L"SELECT CustomerID, Capacity FROM Orders WHERE TrainNum = ? ORDER BY Priority DESC, OrderID ASC";

            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
            if (!SQL_SUCCEEDED(ret)) throw std::runtime_error("Failed to allocate statement handle for orders query.");

            ret = SQLPrepare(stmt, (SQLWCHAR*)ordersQuery.c_str(), SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to prepare orders query.");
            }

            // Bind TrainNum as an integer
            SQLLEN paramLen = sizeof(SQLINTEGER);
            ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &trainNum, 0, &paramLen);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to bind TrainNum parameter for orders query.");
            }

            ret = SQLExecute(stmt);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to execute orders query.");
            }

            SQLINTEGER customerId, capacity;
            SQLLEN indCustomerId, indCapacity;
            while (SQL_SUCCEEDED(SQLFetch(stmt))) {
                ret = SQLGetData(stmt, 1, SQL_C_LONG, &customerId, 0, &indCustomerId);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    throw std::runtime_error("Failed to get CustomerID data.");
                }
                if (indCustomerId == SQL_NULL_DATA) {
                    throw std::runtime_error("CustomerID is NULL.");
                }

                ret = SQLGetData(stmt, 2, SQL_C_LONG, &capacity, 0, &indCapacity);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    throw std::runtime_error("Failed to get Capacity data.");
                }
                if (indCapacity == SQL_NULL_DATA) {
                    throw std::runtime_error("Order Capacity is NULL.");
                }

                orders.push_back({ customerId, capacity });
                std::wcout << L"Fetched Order: CustomerID=" << customerId << L", Capacity=" << capacity << std::endl;
            }

            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            stmt = SQL_NULL_HSTMT;
        }
        catch (const std::runtime_error& e) {
            std::wcerr << L"Error retrieving orders: " << e.what() << std::endl;
            if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        if (orders.empty()) {
            std::wcout << L"No pending orders found for this train." << std::endl;
            return;
        }

        // Step 3: Process orders and select customers
        std::vector<SQLINTEGER> customersToFinalize;
        SQLINTEGER totalCapacity = 0;
        std::wcout << L"Processing orders based on capacity..." << std::endl;
        for (const auto& order : orders) {
            if (totalCapacity >= trainCapacity) {
                std::wcout << L"Train capacity reached. Stopping order processing." << std::endl;
                break;
            }

            std::wcout << L"Considering Order: CustomerID=" << order.customerId
                << L", Capacity=" << order.capacity
                << L". Current Train Usage: " << totalCapacity << L"/" << trainCapacity << std::endl;

            if (totalCapacity + order.capacity <= trainCapacity) {
                totalCapacity += order.capacity;
                if (std::find(customersToFinalize.begin(), customersToFinalize.end(), order.customerId) == customersToFinalize.end()) {
                    customersToFinalize.push_back(order.customerId);
                    std::wcout << L"  -> ACCEPTED. New Train Usage: " << totalCapacity << L"/" << trainCapacity << std::endl;
                }
                else {
                    std::wcout << L"  -> ACCEPTED (Duplicate customer, already added)." << std::endl;
                }
            }
            else {
                std::wcout << L"  -> REJECTED (Exceeds capacity)." << std::endl;
            }
        }
        std::wcout << L"Finished processing orders. Total customers selected: " << customersToFinalize.size() << std::endl;

        // Step 4: Update customer statuses
        if (customersToFinalize.empty()) {
            std::wcout << L"No customers were selected to update." << std::endl;
            return;
        }

        try {
            std::wstring updateQuery = L"UPDATE Customers SET done = 1 WHERE CustomerID IN (";
            for (size_t i = 0; i < customersToFinalize.size(); ++i) {
                updateQuery += (i == 0 ? L"?" : L",?");
            }
            updateQuery += L")";

            ret = SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
            if (!SQL_SUCCEEDED(ret)) throw std::runtime_error("Failed to allocate statement handle for customer update.");

            ret = SQLPrepare(stmt, (SQLWCHAR*)updateQuery.c_str(), SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to prepare customer update query.");
            }

            for (size_t i = 0; i < customersToFinalize.size(); ++i) {
                SQLLEN paramLen = sizeof(SQLINTEGER);
                ret = SQLBindParameter(stmt, static_cast<SQLUSMALLINT>(i + 1), SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &customersToFinalize[i], 0, &paramLen);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    std::wcerr << L"Failed to bind CustomerID " << customersToFinalize[i] << L" for update." << std::endl;
                    throw std::runtime_error("Failed to bind parameter for customer update.");
                }
            }

            ret = SQLExecute(stmt);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to execute customer update query.");
            }

            std::wcout << L"Customer status updates complete. Updated " << customersToFinalize.size() << L" customers." << std::endl;
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        }
        catch (const std::runtime_error& e) {
            std::wcerr << L"Error updating customer status: " << e.what() << std::endl;
            if (stmt != SQL_NULL_HSTMT) SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        }
    }
    */


    // Function to show SQL errors (same as in loginAdmin.h)

    // Convert wstring to string
    std::string wstringToString(const std::wstring& wstr) {
        if (wstr.empty()) {
            return std::string();
        }
        int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);
        if (size_needed == 0) {
            return std::string();
        }
        std::string str(size_needed, 0);
        WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), &str[0], size_needed, nullptr, nullptr);
        return str;
    }

    // Generate random QR code ID - moved up since it's used later   adminID   SQLEndTran
    std::string generateRandomID(int length = 8) {
        const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        std::string id;
        srand(static_cast<unsigned int>(time(nullptr)));
        for (int i = 0; i < length; ++i) {
            id += chars[rand() % chars.size()];
        }
        return id;
    }

    // Delete expired QR codes
    // 
    

   /*
	// This function deletes expired QR codes from the database
    void deleteExpiredIDs(SQLHDBC dbc, bool* running) {
        std::lock_guard<std::recursive_mutex> lock(dbMutex);

        SQLHSTMT stmt = SQL_NULL_HSTMT;
        SQLRETURN ret;
        SQLLEN rowCount = 0;

        // Convert dbc to SQLHANDLE for compatibility
        SQLHANDLE sqlDbc = static_cast<SQLHANDLE>(dbc);

        ret = SQLAllocHandle(SQL_HANDLE_STMT, sqlDbc, &stmt);
        if (!SQL_SUCCEEDED(ret)) {
            MessageBox::Show("Failed to allocate statement handle in deleteExpiredIDs.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        std::wstring deleteQuery = L"DELETE FROM Barcode WHERE ExpirationTime <= ?";




        ret = SQLPrepare(stmt, (SQLWCHAR*)deleteQuery.c_str(), SQL_NTS);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(stmt, SQL_HANDLE_STMT);
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        // Get current time for the query    LogToUI    fav
        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);
        std::tm now_tm;

        errno_t err = localtime_s(&now_tm, &now_c);
        if (err != 0) {
            MessageBox::Show("localtime_s failed in deleteExpiredIDs.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        std::wstringstream currentTimeSSW;
        currentTimeSSW << std::put_time(&now_tm, L"%Y-%m-%d %H:%M:%S");
        std::wstring currentTimeW = currentTimeSSW.str();

        ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_TYPE_TIMESTAMP, 23, 3, (SQLWCHAR*)currentTimeW.c_str(), 0, NULL);
        if (!SQL_SUCCEEDED(ret)) {
            show_error(stmt, SQL_HANDLE_STMT);
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            return;
        }

        ret = SQLExecute(stmt);

        if (SQL_SUCCEEDED(ret)) {
            ret = SQLRowCount(stmt, &rowCount);
            if (SQL_SUCCEEDED(ret) && rowCount > 0) {
                MessageBox::Show("Deleted " + rowCount.ToString() + " expired barcode(s).", "Background Task", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
        else {
            show_error(stmt, SQL_HANDLE_STMT);
        }

        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    }
    
 */


  







    void deleteExpiredIDs(SQLHDBC dbc, bool* running) {
        std::lock_guard<std::recursive_mutex> lock(dbMutex);

        SQLHSTMT stmt = SQL_NULL_HSTMT;
        SQLRETURN ret;
        SQLLEN rowCount = 0;
        SQLHANDLE sqlDbc = static_cast<SQLHANDLE>(dbc);

        try {
            // Start transaction
            ret = SQLSetConnectAttr(sqlDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, 0);
            if (!SQL_SUCCEEDED(ret)) {
                throw std::runtime_error("Failed to disable autocommit.");
            }

            // Allocate statement handle
            ret = SQLAllocHandle(SQL_HANDLE_STMT, sqlDbc, &stmt);
            if (!SQL_SUCCEEDED(ret)) {
                throw std::runtime_error("Failed to allocate statement handle.");
            }

            // Step 1: Get current time
            auto now = std::chrono::system_clock::now();
            std::time_t now_c = std::chrono::system_clock::to_time_t(now);
            std::tm now_tm;
            errno_t err = localtime_s(&now_tm, &now_c);
            if (err != 0) {
                throw std::runtime_error("localtime_s failed.");
            }

            std::wstringstream currentTimeSSW;
            currentTimeSSW << std::put_time(&now_tm, L"%Y-%m-%d %H:%M:%S");
            std::wstring currentTimeW = currentTimeSSW.str();

            // Step 2: Fetch expired TrainNums
            std::vector<std::wstring> trainNumsToDelete;
            std::wstring selectQuery = L"SELECT TrainNum FROM Barcode WHERE ExpirationTime <= ?";
            ret = SQLPrepare(stmt, (SQLWCHAR*)selectQuery.c_str(), SQL_NTS);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to prepare SELECT query for expired barcodes.");
            }

            ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_TYPE_TIMESTAMP, 23, 3, (SQLWCHAR*)currentTimeW.c_str(), 0, nullptr);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to bind parameter for SELECT query.");
            }

            ret = SQLExecute(stmt);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(stmt, SQL_HANDLE_STMT);
                throw std::runtime_error("Failed to execute SELECT query.");
            }

            // Fetch TrainNums
            SQLWCHAR trainNumBuffer[256];
            SQLLEN trainNumLen;
            while (SQL_SUCCEEDED(SQLFetch(stmt))) {
                ret = SQLGetData(stmt, 1, SQL_C_WCHAR, trainNumBuffer, sizeof(trainNumBuffer), &trainNumLen);
                if (SQL_SUCCEEDED(ret) && trainNumLen != SQL_NULL_DATA) {
                    trainNumsToDelete.push_back(std::wstring(trainNumBuffer));
                }
            }

            // Free statement handle for reuse
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
            stmt = SQL_NULL_HSTMT;

            // Step 3: Process each TrainNum
            rowCount = 0;
            for (const auto& trainNum : trainNumsToDelete) {
                // Check if running flag is false (optional cancellation)
                if (running && !*running) {
                    throw std::runtime_error("Operation cancelled by running flag.");
                }

                // Allocate new statement handle
                ret = SQLAllocHandle(SQL_HANDLE_STMT, sqlDbc, &stmt);
                if (!SQL_SUCCEEDED(ret)) {
                    throw std::runtime_error("Failed to allocate statement handle for processing TrainNum.");
                }

                // Check if chats exist for this TrainNum
                std::wstring checkChatQuery = L"SELECT COUNT(*) FROM Chat WHERE TrainNum = ?";
                ret = SQLPrepare(stmt, (SQLWCHAR*)checkChatQuery.c_str(), SQL_NTS);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    throw std::runtime_error("Failed to prepare chat count query.");
                }

                SQLLEN paramLen = trainNum.length() * sizeof(SQLWCHAR);
                ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, trainNum.length(), 0, (SQLPOINTER)trainNum.c_str(), 0, &paramLen);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    throw std::runtime_error("Failed to bind parameter for chat count query.");
                }

                ret = SQLExecute(stmt);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    throw std::runtime_error("Failed to execute chat count query.");
                }

                SQLBIGINT chatCount;
                SQLLEN chatCountLen;
                ret = SQLFetch(stmt);
                if (SQL_SUCCEEDED(ret)) {
                    ret = SQLGetData(stmt, 1, SQL_C_SBIGINT, &chatCount, sizeof(chatCount), &chatCountLen);
                    if (!SQL_SUCCEEDED(ret) || chatCountLen == SQL_NULL_DATA) {
                        chatCount = 0;
                    }
                }
                else {
                    chatCount = 0;
                }

                SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                stmt = SQL_NULL_HSTMT;

                // If chats exist, delete them
                if (chatCount > 0) {
                    ret = SQLAllocHandle(SQL_HANDLE_STMT, sqlDbc, &stmt);
                    if (!SQL_SUCCEEDED(ret)) {
                        throw std::runtime_error("Failed to allocate statement handle for deleting chats.");
                    }

                    std::wstring deleteChatQuery = L"DELETE FROM Chat WHERE TrainNum = ?";
                    ret = SQLPrepare(stmt, (SQLWCHAR*)deleteChatQuery.c_str(), SQL_NTS);
                    if (!SQL_SUCCEEDED(ret)) {
                        show_error(stmt, SQL_HANDLE_STMT);
                        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                        throw std::runtime_error("Failed to prepare chat delete query.");
                    }

                    paramLen = trainNum.length() * sizeof(SQLWCHAR);
                    ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, trainNum.length(), 0, (SQLPOINTER)trainNum.c_str(), 0, &paramLen);
                    if (!SQL_SUCCEEDED(ret)) {
                        show_error(stmt, SQL_HANDLE_STMT);
                        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                        throw std::runtime_error("Failed to bind parameter for chat delete query.");
                    }

                    ret = SQLExecute(stmt);
                    if (!SQL_SUCCEEDED(ret)) {
                        show_error(stmt, SQL_HANDLE_STMT);
                        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                        throw std::runtime_error("Failed to execute chat delete query.");
                    }

                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    stmt = SQL_NULL_HSTMT;
                }

                // Delete the barcode
                ret = SQLAllocHandle(SQL_HANDLE_STMT, sqlDbc, &stmt);
                if (!SQL_SUCCEEDED(ret)) {
                    throw std::runtime_error("Failed to allocate statement handle for deleting barcode.");
                }

                std::wstring deleteBarcodeQuery = L"DELETE FROM Barcode WHERE TrainNum = ? AND ExpirationTime <= ?";
                ret = SQLPrepare(stmt, (SQLWCHAR*)deleteBarcodeQuery.c_str(), SQL_NTS);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    throw std::runtime_error("Failed to prepare barcode delete query.");
                }

                // Bind TrainNum
                paramLen = trainNum.length() * sizeof(SQLWCHAR);
                ret = SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, trainNum.length(), 0, (SQLPOINTER)trainNum.c_str(), 0, &paramLen);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    throw std::runtime_error("Failed to bind TrainNum for barcode delete query.");
                }

                // Bind ExpirationTime
                ret = SQLBindParameter(stmt, 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_TYPE_TIMESTAMP, 23, 3, (SQLWCHAR*)currentTimeW.c_str(), 0, nullptr);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    throw std::runtime_error("Failed to bind ExpirationTime for barcode delete query.");
                }

                ret = SQLExecute(stmt);
                if (!SQL_SUCCEEDED(ret)) {
                    show_error(stmt, SQL_HANDLE_STMT);
                    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                    throw std::runtime_error("Failed to execute barcode delete query.");
                }

                SQLLEN barcodeRowCount;
                ret = SQLRowCount(stmt, &barcodeRowCount);
                if (SQL_SUCCEEDED(ret)) {
                    rowCount += barcodeRowCount;
                }

                SQLFreeHandle(SQL_HANDLE_STMT, stmt);
                stmt = SQL_NULL_HSTMT;
            }

            // Commit transaction
            ret = SQLEndTran(SQL_HANDLE_DBC, sqlDbc, SQL_COMMIT);
            if (!SQL_SUCCEEDED(ret)) {
                show_error(sqlDbc, SQL_HANDLE_DBC);
                throw std::runtime_error("Failed to commit transaction.");
            }

            // Display result
            if (rowCount > 0) {
                MessageBox::Show("Deleted " + gcnew String(std::to_wstring(rowCount).c_str()) + " expired barcode(s).", "Background Task", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
        catch (const std::exception& e) {
            // Rollback on error
            SQLEndTran(SQL_HANDLE_DBC, sqlDbc, SQL_ROLLBACK);
            MessageBox::Show(gcnew String(e.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
        catch (...) {
            // Handle unexpected errors
            SQLEndTran(SQL_HANDLE_DBC, sqlDbc, SQL_ROLLBACK);
            MessageBox::Show("An unexpected error occurred while deleting expired IDs.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }

        // Re-enable autocommit
        SQLSetConnectAttr(sqlDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);

        // Free statement handle if allocated
        if (stmt != SQL_NULL_HSTMT) {
            SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        }
    }
    





    // Background thread to delete expired QR codes
    void backgroundDeleteExpiredIDs(SQLHDBC dbc, bool* running) {
        while (*running) {
            try {
                auto now = std::chrono::system_clock::now();
                std::time_t now_c = std::chrono::system_clock::to_time_t(now);
                std::tm now_tm;

                errno_t err = localtime_s(&now_tm, &now_c);
                if (err != 0) {
                    // Log the error instead of showing a MessageBox
                    std::this_thread::sleep_for(std::chrono::seconds(10));
                    continue;
                }

                std::wstringstream currentTimeSSW;
                currentTimeSSW << std::put_time(&now_tm, L"%Y-%m-%d %H:%M:%S");
                std::wstring currentTimeW = currentTimeSSW.str();

                deleteExpiredIDs(dbc, running);

                // Sleep in smaller increments to check running more frequently
                for (int i = 0; i < 10 && *running; i++) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                }
            }
            catch (const std::exception& e) {
                // Log the error instead of showing a MessageBox
                std::this_thread::sleep_for(std::chrono::seconds(30));
            }
        }
    }

    // Print SQL error
    void printSQLError(SQLHDBC dbc) {
        SQLWCHAR sqlState[6], sqlErrorMessage[256];
        SQLINTEGER nativeError;
        SQLSMALLINT textLength;
        SQLRETURN ret;

        ret = SQLGetDiagRec(SQL_HANDLE_DBC, dbc, 1, sqlState, &nativeError, sqlErrorMessage, sizeof(sqlErrorMessage) / sizeof(SQLWCHAR), &textLength);
        if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
            MessageBox::Show("SQL State: " + gcnew String(sqlState) + "\nError Message: " + gcnew String(sqlErrorMessage), "SQL Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    // Get TrainNum by AdminID
    std::string getTrainNumByAdminID(SQLHDBC dbc, int adminID) {
        std::lock_guard<std::recursive_mutex> lock(dbMutex);
        SQLHSTMT stmt;
        SQLRETURN ret;
        std::string trainNum = "";

        // Convert dbc to SQLHANDLE for compatibility
        SQLHANDLE sqlDbc = static_cast<SQLHANDLE>(dbc);

        std::wstring query = L"SELECT TrainNum FROM Admins WHERE AdminID = " + std::to_wstring(adminID);

        SQLAllocHandle(SQL_HANDLE_STMT, sqlDbc, &stmt);
        ret = SQLExecDirect(stmt, (SQLWCHAR*)query.c_str(), SQL_NTS);

        if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
            SQLWCHAR trainNumBuffer[100];
            SQLLEN trainNumLen;

            ret = SQLFetch(stmt);
            if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
                SQLGetData(stmt, 1, SQL_C_WCHAR, trainNumBuffer, sizeof(trainNumBuffer), &trainNumLen);
                trainNum = wstringToString(std::wstring(trainNumBuffer));
            }
            else {
                MessageBox::Show("No TrainNum found for AdminID " + adminID.ToString(), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
        else {
            printSQLError(dbc);
        }

        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        return trainNum;
    }


    // Print QR codes for the train
    void printQRCodesByTrainNum(SQLHDBC dbc, const std::string& trainNum, System::Windows::Forms::ListBox^ qrListBox) {
        std::lock_guard<std::recursive_mutex> lock(dbMutex);
        SQLHSTMT stmt;
        SQLRETURN ret;

        // Convert dbc to SQLHANDLE for compatibility
        SQLHANDLE sqlDbc = static_cast<SQLHANDLE>(dbc);

        SQLAllocHandle(SQL_HANDLE_STMT, sqlDbc, &stmt);

        std::wstring query = L"SELECT QRCode, ExpirationTime FROM Barcode WHERE TrainNum = N'" +
            std::wstring(trainNum.begin(), trainNum.end()) + L"'";

        ret = SQLExecDirect(stmt, (SQLWCHAR*)query.c_str(), SQL_NTS);

        if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
            SQLWCHAR qrCodeBuffer[100];
            SQLWCHAR expirationBuffer[100];
            SQLLEN qrLen, expLen;

            qrListBox->Items->Clear(); // Clear previous items
            qrListBox->Items->Add("--- QR Codes for Train Number: " + gcnew String(trainNum.c_str()) + " ---");

            while ((ret = SQLFetch(stmt)) != SQL_NO_DATA) {
                SQLGetData(stmt, 1, SQL_C_WCHAR, qrCodeBuffer, sizeof(qrCodeBuffer), &qrLen);
                SQLGetData(stmt, 2, SQL_C_WCHAR, expirationBuffer, sizeof(expirationBuffer), &expLen);

                qrListBox->Items->Add("QR Code: " + gcnew String(qrCodeBuffer));
                qrListBox->Items->Add("Expiration Time: " + gcnew String(expirationBuffer));
                qrListBox->Items->Add("-----------------------------");
            }
        }
        else {
            printSQLError(dbc);
        }

        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    }



    // Generate and insert QR code
    void generateAndInsertQRCode(SQLHDBC dbc, const std::string& adminTrainNum, int year, int month, int day, int hour, int minute, int second, System::Windows::Forms::ListBox^ qrListBox) {
        std::string qrCode = generateRandomID();

        std::tm expire_tm = {};
        expire_tm.tm_year = year - 1900;
        expire_tm.tm_mon = month - 1;
        expire_tm.tm_mday = day;
        expire_tm.tm_hour = hour;
        expire_tm.tm_min = minute;
        expire_tm.tm_sec = second;

        std::time_t expire_time_t = std::mktime(&expire_tm);
        auto expire_time = std::chrono::system_clock::from_time_t(expire_time_t);

        std::wstringstream ss;
        ss << std::put_time(&expire_tm, L"%Y-%m-%d %H:%M:%S");
        std::string expirationTime = wstringToString(ss.str());

        // Insert into Barcode table
        std::lock_guard<std::recursive_mutex> lock(dbMutex);
        SQLHSTMT stmt;

        // Convert dbc to SQLHANDLE for compatibility
        SQLHANDLE sqlDbc = static_cast<SQLHANDLE>(dbc);

        SQLAllocHandle(SQL_HANDLE_STMT, sqlDbc, &stmt);

        std::wstring insertQuery = L"INSERT INTO Barcode (ExpirationTime, QRCode, TrainNum) VALUES (CONVERT(DATETIME, N'" +
            std::wstring(expirationTime.begin(), expirationTime.end()) + L"', 120), N'" +
            std::wstring(qrCode.begin(), qrCode.end()) + L"', N'" +
            std::wstring(adminTrainNum.begin(), adminTrainNum.end()) + L"')";

        SQLRETURN ret = SQLExecDirect(stmt, (SQLWCHAR*)insertQuery.c_str(), SQL_NTS);

        if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
            MessageBox::Show("QR Code successfully inserted into Barcode.", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else {
            printSQLError(dbc);
        }

        SQLFreeHandle(SQL_HANDLE_STMT, stmt);

        // Display updated QR codes
        printQRCodesByTrainNum(dbc, adminTrainNum, qrListBox);
    }























}
//std::lock_guard<std::mutex>