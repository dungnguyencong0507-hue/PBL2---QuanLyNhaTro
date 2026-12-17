#include <atomic>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <header.h>
#include <Nhatro.h>
#include <BillManager.h>
#include <RoomManager.h>
#include <TenantManager.h>
#include <ConsoleUI.h>
using namespace std;

Nhatro* database = nullptr;
mutex saveMutex;
atomic<bool> cleanExit(false);

void SaveData()
{
    lock_guard<mutex> lock(saveMutex);
    if (database == nullptr) return;
    database->SaveGeneralData("General.txt");
    database->SaveRoomData("Room.txt", "Bill.txt", "Furnishing.txt", "Damage.txt");
    database->SaveTenantData("Tenant.txt");
}

bool ConfirmSaveAndExit()
{
    int choice = MessageBoxA(
        NULL,
        "Ban co muon luu lai du lieu truoc khi thoat khong?",
        "Xac nhan luu",
        MB_YESNOCANCEL | MB_ICONQUESTION | MB_TOPMOST
    );

    if (choice == IDCANCEL) return false;
    if (choice == IDYES) {
        SaveData();
    }
    cleanExit = true;
    return true;
}

BOOL WINAPI ConsoleHandler(DWORD signal) {
    if (signal == CTRL_CLOSE_EVENT) {
        if (!cleanExit && database != nullptr) {
            atomic<bool> userAnswered(false);
            atomic<bool> savedByTimeout(false);

            thread autoSaveGuard([&userAnswered, &savedByTimeout]() {
                for (int i = 0; i < 35; ++i) {
                    if (userAnswered.load()) return;
                    Sleep(100);
                }
                if (!userAnswered.load()) {
                    try {
                        SaveData();
                        savedByTimeout.store(true);
                    }
                    catch (...) {
                    }
                }
            });

            int choice = MessageBoxA(
                NULL,
                "Ban co muon luu lai du lieu truoc khi thoat khong?\n(Se tu dong luu neu khong chon kip)",
                "Xac nhan luu",
                MB_YESNO | MB_ICONQUESTION | MB_TOPMOST
            );

            userAnswered.store(true);
            if (autoSaveGuard.joinable()) autoSaveGuard.join();

            if (choice == IDYES && !savedByTimeout.load()) {
                try {
                    SaveData();
                }
                catch (...) {
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

void ShowInformation(int x, int y)
{
    Console::SetColor(Console::YELLOW);
    Console::Goto(x, y-6);
    cout << "PBL2 - Do an co so lap trinh";
    Console::Goto(x, y-5);
    cout << "De tai: Chuong trinh quan ly nha tro";
    Console::Goto(x, y-3);
    cout << "Sinh vien thuc hien:";
    Console::Goto(x, y-2);
    cout << "  - Nguyen Cong Dung   MSSV: 102250113    Lop: 25T_DT3";
    Console::Goto(x, y-1);
    cout << "  - Nguyen Van Tai     MSSV: 102250143    Lop: 25T_DT3";
    Console::Goto(x, y);
    cout << "Giang vien huong dan: Do Thi Tuyet Hoa";
}

int main()
{
    try {
        if (!SetConsoleOutputCP(CP_UTF8) || !SetConsoleCP(CP_UTF8))
            throw runtime_error("Khong the cai dat ma hoa UTF-8 cho console!");
        SetConsoleCtrlHandler(ConsoleHandler, TRUE);

        Nhatro& nhatro = Nhatro::GetInstance();
        database = &nhatro;

        nhatro.LoadGeneralData("General.txt");
        nhatro.LoadRoomData("Room.txt", "Bill.txt", "Furnishing.txt", "Damage.txt");
        nhatro.LoadTenantData("Tenant.txt");
        Sleep(1000);
        system("cls");

        MenuBox menu(2, 2, 40, "QUAN LY NHA TRO");
        menu.AddOption("Quan ly phong");
        menu.AddOption("Quan ly khach thue");
        menu.AddOption("Quan ly hoa don va dien nuoc");
        menu.AddOption("Thoat");
        string dateStr = to_string(Nhatro::today);
        SingleLineBox dateBox(menu.GetX(), menu.GetY() - 3, 40, "Ngay hien tai", dateStr);

        bool running = true;
        int choice;
        Console::Key key;
        while (running){
        try {
            system("cls");
            menu.GoToCenter(0, 13);
            dateBox.ResetPosition(menu.GetX(), menu.GetY() - 3);
            ShowInformation(dateBox.GetX(), dateBox.GetY() - 2);
            dateBox.Draw();
            menu.Draw();

            choice = menu(key);
            switch (choice){
                case 0:
                    ManageRooms(nhatro);
                    break;
                case 1:
                    ManageTenants(nhatro);
                    break;
                case 2:
                    ManageBills(nhatro);
                    break;
                case 3:
                    if (ConfirmSaveAndExit()) running = false;
                    break;
                default:
                    break;
            }
        }
        catch (const exception& error){
            Console::Goto(menu.GetX(), menu.GetY() + menu.GetH());
            Console::SetColor(Console::RED);
            cerr << "\nLoi: " << error.what();
        }
        catch (const char* error){
            Console::Goto(menu.GetX(), menu.GetY() + menu.GetH());
            Console::SetColor(Console::RED);
            cerr << "\nLoi: " << error;
        }
        }
    }
    catch (const exception& error){
        cerr << "\nLoi: " << error.what();
        return 1;
    }
    catch (const char* error){
        cerr << "\nLoi: " << error;
        return 1;
    }
    return 0;
}