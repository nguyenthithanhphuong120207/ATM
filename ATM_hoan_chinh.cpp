#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <conio.h>
using namespace std;

// ==========================================
// 1. TEMPLATE DANH SÁCH LIÊN KẾT
// ==========================================
template <typename T>
struct Node {
    T data;
    Node* next;
    Node(T val) : data(val), next(nullptr) {}
};
template <typename T>
class LinkedList {
private:
    Node<T>* head;
public:
    LinkedList() : head(nullptr) {}
    void insert(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (!head) head = newNode;
        else {
            Node<T>* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
    }
    Node<T>* find(string id) {
        Node<T>* cur = head;
        while (cur) {
            if (cur->data.id == id) return cur;
            cur = cur->next;
        }
        return nullptr;
    }
    Node<T>* getHead() { return head; }
    ~LinkedList() {
        while (head) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ==========================================
// 2. CLASS ACCOUNTINFO
// ==========================================
class AccountInfo {
public:
    string id;
    string name;
    double balance;
    string accountType;
    string openDate;
    string status;
    string cccd;

    AccountInfo(string id = "", string name = "", double balance = 0.0,
                string accountType = "", string openDate = "", string status = "HoatDong", string cccd = "")
        : id(id), name(name), balance(balance),
          accountType(accountType), openDate(openDate), status(status), cccd(cccd) {}

    void saveToFile() {
        ofstream outFile(id + ".txt");
        if (outFile.is_open()) {
            outFile << id << "\n"
                    << name << "\n"
                    << fixed << setprecision(0) << balance << "\n"
                    << accountType << "\n"
                    << openDate << "\n"
                    << status << "\n"
                    << cccd << "\n";
            outFile.close();
        }
    }
    bool loadFromFile(string accId) {
        ifstream inFile(accId + ".txt");
        if (inFile.is_open()) {
            getline(inFile, id);
            getline(inFile, name);
            inFile >> balance;
            inFile.ignore();
            getline(inFile, accountType);
            getline(inFile, openDate);
            getline(inFile, status);
            getline(inFile, cccd);
            inFile.close();
            return true;
        }
        return false;
    }
};

// ==========================================
// 3. CLASS CARD
// ==========================================
class Card {
public:
    string id;
    string pin;
    Card(string id = "", string pin = "") : id(id), pin(pin) {}
};

// ==========================================
// 4. CLASS SYSTEMMANAGER
// ==========================================
class SystemManager {
public:
    static bool authenticateAdmin(string user, string pass) {
        ifstream file("Admin.txt");
        if (!file.is_open()) {
            ofstream outFile("Admin.txt");
            outFile << "Admin 123456\nManager abc123\nRoot rootpass\n";
            outFile.close();
            file.open("Admin.txt");
        }
        string u, p;
        while (file >> u >> p) {
            if (u == user && p == pass) {
                file.close();
                return true;
            }
        }
        file.close();
        return false;
    }

    static LinkedList<Card> loadTheTu() {
        LinkedList<Card> cardList;
        ifstream file("TheTu.txt");
        if (!file.is_open()) {
            ofstream outFile("TheTu.txt");
            // 10 tai khoan mac dinh: moi tai khoan co day du thong tin
            const string ids[10] = {"25670787013021", "44463998825047", "29637549160158",
                                    "24425663299753", "86754897461584", "93103695609730",
                                    "14472873095577", "23185677576814", "42741474740363",
                                    "94724695365329"};
            const string pins[10] = {"482915", "730264", "159038", "624871", "901357",
                                     "346082", "275649", "813406", "567120", "294758"};
            const string names[10] = {
                "Nguyen Van An", "Tran Thi Binh", "Le Hoang Nam", "Pham Minh Anh",
                "Hoang Thi Lan", "Vo Quoc Bao", "Dang Ngoc Mai", "Bui Thanh Tung",
                "Do Phuong Thao", "Nguyen Minh Khang"
            };
            // CCCD gia lap, moi so gom 12 chu so
            const string cccds[10] = {
                "079201000001", "079201000002", "079201000003", "079201000004",
                "079201000005", "079201000006", "079201000007", "079201000008",
                "079201000009", "079201000010"
            };
            const string accountTypes[10] = {
                "Thanh toan", "Tiet kiem", "Thanh toan", "Tiet kiem", "Thanh toan",
                "Thanh toan", "Tiet kiem", "Thanh toan", "Tiet kiem", "Thanh toan"
            };
            const string openDates[10] = {
                "2025-01-15", "2025-02-20", "2025-03-10", "2025-04-05", "2025-05-18",
                "2025-06-12", "2025-07-22", "2025-08-09", "2025-09-14", "2025-10-25"
            };
            for (int i = 0; i < 10; ++i) {
                outFile << ids[i] << " " << pins[i] << "\n";
                // Tao file thong tin + lich su cho tung the (so du mac dinh 100000 VND)
                createNewAccountFiles(ids[i], names[i], 100000, accountTypes[i], openDates[i], cccds[i]);
            }
            outFile.close();
            file.open("TheTu.txt");
        }
        string id, pin;
        while (file >> id >> pin) {
            cardList.insert(Card(id, pin));
        }
        file.close();
        return cardList;
    }

    static string inputHiddenPassword() {
        string pass = "";
        char ch;
        while ((ch = _getch()) != 13) {
            if (ch == 8) {
                if (!pass.empty()) {
                    pass.pop_back();
                    cout << "\b \b";
                }
            } else if (ch >= 32 && ch <= 126) {
                pass.push_back(ch);
                cout << '*';
            }
        }
        cout << endl;
        return pass;
    }

    static void createNewAccountFiles(string id, string name, double initialBalance,
                                      string accType, string openDate, string cccd) {
        AccountInfo acc(id, name, initialBalance, accType, openDate, "HoatDong", cccd);
        acc.saveToFile();
        ofstream logFile(id + "_LichSu.txt");
        if (logFile.is_open()) {
            logFile << "Lich su giao dich toi tai khoan: " << id ;
            logFile.close();
        }
    }

    static void saveTheTuToFile(LinkedList<Card>& cardList) {
        ofstream outFile("TheTu.txt");
        if (!outFile.is_open()) {
            cout << "[Loi] Khong the cap nhat.\n";
            return;
        }
        Node<Card>* cur = cardList.getHead();
        while (cur) {
            outFile << cur->data.id << " " << cur->data.pin << "\n";
            cur = cur->next;
        }
        outFile.close();
    }

    static bool deleteAccount(string id, LinkedList<Card>& cardList) {
        Node<Card>* cur = cardList.getHead();
        Node<Card>* prev = nullptr;
        while (cur) {
            if (cur->data.id == id) {
                if (prev == nullptr) {
                    cardList = LinkedList<Card>();
                    Node<Card>* nextNode = cur->next;
                    while (nextNode) {
                        cardList.insert(nextNode->data);
                        nextNode = nextNode->next;
                    }
                } else {
                    prev->next = cur->next;
                }
                delete cur;
                saveTheTuToFile(cardList);
                remove((id + ".txt").c_str());
                remove((id + "_LichSu.txt").c_str());
                remove((id + "_lock.txt").c_str());
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    static bool unlockAccount(string id) {
        string lockFile = id + "_lock.txt";
        ifstream in(lockFile);
        if (!in.good()) return false;
        in.close();
        return remove(lockFile.c_str()) == 0;
    }
};

// ==========================================
// 5. CLASS USERSESSION
// ==========================================
class UserSession {
private:
    string userID;
    string pin;
    AccountInfo account;
    LinkedList<Card>& cardList;
    int wrongPinCount = 0;

    bool isLocked() {
        string lockFile = userID + "_lock.txt";
        ifstream in(lockFile);
        return in.good();
    }
    void lockAccount() {
        ofstream out(userID + "_lock.txt");
        if (out.is_open()) {
            out << "locked";
            out.close();
        }
    }
    void updatePinInFile() {
        SystemManager::saveTheTuToFile(cardList);
    }
    void logTransaction(const string& type, double amount, const string& targetID = "") {
        ofstream logFile(userID + "_LichSu.txt", ios::app);
        if (!logFile.is_open()) {
            cout << "[Loi] Khong mo duoc lich su giao dich!\n";
            return;
        }
        time_t now = time(0);
        tm* ltm = localtime(&now);
        char timeStr[30];
        strftime(timeStr, 30, "%Y-%m-%d %H:%M:%S", ltm);

        logFile << "[" << timeStr << "] ";
        if (type == "RutTien") {
            logFile << "Rut tien: " << fixed << setprecision(0) << amount << " " << account.accountType << "\n";
        } else if (type == "ChuyenTien") {
            logFile << "Chuyen tien: " << fixed << setprecision(0) << amount << " " << account.accountType
                    << " den tai khoan " << targetID << "\n";
        } else if (type == "NhanTien") {
            logFile << "Nhan tien: " << fixed << setprecision(0) << amount << " " << account.accountType
                    << " tu tai khoan " << targetID << "\n";
        }
        logFile.close();
    }

public:
    UserSession(string id, string pin, LinkedList<Card>& cards) : userID(id), pin(pin), cardList(cards) {
        account.loadFromFile(userID);
    }

    bool login() {
        if (isLocked()) {
            cout << "[Loi] Tai khoan bi khoa do nhap sai qua 3 lan.\n";
            return false;
        }

        Node<Card>* current = cardList.getHead();
        while (current) {
            if (current->data.id == userID) {
                if (current->data.pin == pin) {
                    cout << "[Thanh cong] Dang nhap thanh cong\n";
                    return true;
                } else {
                    wrongPinCount++;
                    cout << "[Loi] Ma Pin sai! Lan thu " << wrongPinCount << "/3\n";
                    if (wrongPinCount >= 3) {
                        lockAccount();
                        cout << "[Loi] Tai khoan bi khoa vi nhap sai 3 lan.\n";
                        return false;
                    }
                    return false;
                }
            }
            current = current->next;
        }
        cout << "[Loi] Tai khoan khong ton tai.\n";
        return false;
    }

    void viewAccountInfo() {
        if (!account.loadFromFile(userID)) {
            cout << "[Loi] Khong doc duoc thong tin tai khoan!\n";
            return;
        }
        cout << "\n*** Thong tin tai khoan ***\n";
        cout << "Ho va ten: " << account.name << "\n";
        cout << "So tai khoan: " << account.id << "\n";
        cout << "So du tai khoan: " << fixed << setprecision(0) << account.balance << "\n";
        cout << "Loai tai khoan: " << account.accountType << "\n";
        cout << "Ngay mo tai khoan: " << account.openDate << "\n";
        cout << "Trang thai tai khoan: " << account.status << "\n";
        if (account.cccd.length() >= 3) {
            string hidden(account.cccd.length() - 3, '*');
            cout << "So CCCD: " << hidden << account.cccd.substr(account.cccd.length() - 3) << "\n";
        } else {
            cout << "So CCCD: " << account.cccd << "\n";
        }
    }

    void withdraw() {
        double amount;
        while (true) {
            cout << "Nhap so tien can rut (>= 50000, boi so cua 50000, du >=50000 trong tai khoan): ";
            cin >> amount;
            if (amount < 50000) {
                cout << "[Loi] So tien rut phai >= 50,000 VND.\n";
                continue;
            }
            if (int(amount) % 50000 != 0) {
                cout << "[Loi] So tien rut phai la boi so cua 50,000 VND.\n";
                continue;
            }
            if (account.balance - amount < 50000) {
                cout << "[Loi] So du phai con lai toi thieu 50,000 VND. Nhap 0 de huy giao dich.\n";
                continue;
            }
            break;
        }
        cout << "Xac nhan rut " << fixed << setprecision(0) << amount << " VND? (y/n): ";
        char confirm;
        cin >> confirm;
        if (confirm == 'y' || confirm == 'Y') {
            account.balance -= amount;
            account.saveToFile();
            logTransaction("RutTien", amount);
            cout << "[Thanh cong] Rut tien thanh cong\n";
        } else {
            cout << "[Huy] Giao dich bi huy.\n";
        }
    }

    void transfer() {
        string toID;
        double amount;
        cout << "Nhap so tai khoan nhan tien (14 chu so, nhap 0 de huy): ";
        cin >> toID;
        if (toID == "0") {
            cout << "[Huy] Giao dich chuyen tien da bi huy.\n";
            return;
        }

        AccountInfo accTo;
        if (!accTo.loadFromFile(toID)) {
            cout << "[Loi] Tai khoan nhan tien khong ton tai.\n";
            return;
        }

        while (true) {
            cout << "Nhap so tien can chuyen (>= 50000, boi so cua 50000, du >= 50000 trong tai khoan; nhap 0 de huy): ";
            if (!(cin >> amount)) {
                cout << "[Loi] Du lieu khong hop le. Giao dich chuyen tien da bi huy.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                return;
            }
            if (amount == 0) {
                cout << "[Huy] Giao dich chuyen tien da bi huy.\n";
                return;
            }
            if (amount < 50000) {
                cout << "[Loi] So tien chuyen phai >= 50,000 VND. Nhap 0 de huy giao dich.\n";
                continue;
            }
            if (int(amount) % 50000 != 0) {
                cout << "[Loi] So tien chuyen phai la boi so cua 50,000 VND. Nhap 0 de huy giao dich.\n";
                continue;
            }
            if (account.balance - amount < 50000) {
                cout << "[Loi] So du phai con lai toi thieu 50,000 VND.\n";
                continue;
            }
            break;
        }

        cout << "Xac nhan chuyen " << fixed << setprecision(0) << amount << " VND toi tai khoan " << toID << " - " << accTo.name << "? (y/n): ";
        char confirm;
        cin >> confirm;
        if (confirm == 'y' || confirm == 'Y') {
            account.balance -= amount;
            account.saveToFile();

            accTo.balance += amount;
            accTo.saveToFile();

            logTransaction("ChuyenTien", amount, toID);

            ofstream logFile(toID + "_LichSu.txt", ios::app);
            if (logFile.is_open()) {
                time_t now = time(0);
                tm* ltm = localtime(&now);
                char timeStr[30];
                strftime(timeStr, 30, "%Y-%m-%d %H:%M:%S", ltm);
                logFile << "[" << timeStr << "] Nhan tien: " << fixed << setprecision(0) << amount << " "
                        << accTo.accountType << " tu tai khoan " << userID << "\n";
                logFile.close();
            }

            cout << "[Thanh cong] Chuyen tien thanh cong!\n";
        } else {
            cout << "[Huy] Giao dich bi huy.\n";
        }
    }

    void viewTransactionHistory() {
        ifstream logFile(userID + "_LichSu.txt");
        if (!logFile.is_open()) {
            cout << "[Loi] Khong tim thay lich su giao dich.\n";
            return;
        }
        cout << "\n*** LICH SU GIAO DICH ***\n";
        string line;
        while (getline(logFile, line)) {
            cout << line << "\n";
        }
        logFile.close();
    }

    void changePin() {
        string oldPin, newPin1, newPin2;
        cout << "Nhap ma Pin cu (nhap 0 de huy): ";
        oldPin = SystemManager::inputHiddenPassword();
        if (oldPin == "0") {
            cout << "[Huy] Giao dich doi ma Pin da bi huy.\n";
            return;
        }
        if (oldPin != pin) {
            cout << "[Loi] Ma Pin cu khong dung.\n";
            return;
        }
        cout << "Nhap ma Pin moi (6 chu so, nhap 0 de huy): ";
        newPin1 = SystemManager::inputHiddenPassword();
        if (newPin1 == "0") {
            cout << "[Huy] Giao dich doi ma Pin da bi huy.\n";
            return;
        }
        if (newPin1.length() != 6) {
            cout << "[Loi] Ma Pin phai co 6 chu so.\n";
            return;
        }
        cout << "Nhap lai ma Pin moi (nhap 0 de huy): ";
        newPin2 = SystemManager::inputHiddenPassword();
        if (newPin2 == "0") {
            cout << "[Huy] Giao dich doi ma Pin da bi huy.\n";
            return;
        }

        if (newPin1 != newPin2) {
            cout << "[Loi] Ma Pin moi khong trung khop.\n";
            return;
        }

        Node<Card>* current = cardList.getHead();
        while (current) {
            if (current->data.id == userID) {
                current->data.pin = newPin1;
                pin = newPin1;
                break;
            }
            current = current->next;
        }
        updatePinInFile();
        cout << "[Thanh cong] Doi ma Pin thanh cong!\n";
    }
};

// ==========================================
// 6. MENU ADMIN
// ==========================================
void adminMenu(LinkedList<Card>& cardList) {
    while (true) {
        cout << "\n*** MENU ***\n";
        cout << "1. Xem danh sach tai khoan\n";
        cout << "2. Them tai khoan moi\n";
        cout << "3. Xoa tai khoan\n";
        cout << "4. Mo khoa tai khoan\n";
        cout << "5. Thoat\n";
        int choice; cin >> choice;
        if (choice == 1) {
            Node<Card>* cur = cardList.getHead();
            cout << "\nDanh sach TheTu:\n";
            while (cur) {
                cout << "ID: " << cur->data.id << " - Pin: " << cur->data.pin << "\n";
                cur = cur->next;
            }
        } else if (choice == 2) {
            string newID;
            while (true) {
                cout << "Nhap ma so tai khoan moi (14 chu so): ";
                cin >> newID;
                if (newID.length() != 14) {
                    cout << "[Loi] ID phai co 14 chu so.\n";
                    continue;
                }
                if (cardList.find(newID)) {
                    cout << "[Loi] ID da ton tai, vui long nhap ID khac.\n";
                    continue;
                }
                break;
            }
            cin.ignore();
            cout << "Nhap ten chu tai khoan: ";
            string newName;
            getline(cin, newName);

            cout << "Nhap loai tai khoan (Tiet kiem, Thanh toan,...): ";
            string accType;
            getline(cin, accType);

            time_t now = time(0);
            tm *ltm = localtime(&now);
            char dateChar[11];
            strftime(dateChar, sizeof(dateChar), "%Y-%m-%d", ltm);
            string openDate = dateChar;

            cout << "Nhap so CCCD: ";
            string cccd;
            getline(cin, cccd);

            double initialBalance;
            cout << "Nhap so du khoi tao: ";
            cin >> initialBalance;
            if (initialBalance < 50000) initialBalance = 50000;

            cardList.insert(Card(newID, "123456"));
            SystemManager::saveTheTuToFile(cardList);
            SystemManager::createNewAccountFiles(newID, newName, initialBalance, accType, openDate, cccd);

            cout << "[Thanh cong] Them tai khoan moi thanh cong! Ma Pin mac dinh la 123456\n";
        } else if (choice == 3) {
            string delID;
            cout << "Nhap ID de xoa: ";
            cin >> delID;
            if (SystemManager::deleteAccount(delID, cardList)) {
                cout << "[Thanh cong] Xoa tai khoan thanh cong.\n";
            } else {
                cout << "[Loi] Xoa tai khoan khong thanh cong, ID khong ton tai.\n";
            }
        } else if (choice == 4) {
            string unlockID;
            cout << "Nhap ID de mo khoa: ";
            cin >> unlockID;
            if (SystemManager::unlockAccount(unlockID)) {
                cout << "[Thanh cong] Mo khoa tai khoan thanh cong.\n";
            } else {
                cout << "[Loi] Tai khoan chua bi khoa hoac ID khong ton tai.\n";
            }
        } else if (choice == 5) {
            cout << "Dang xuat Admin!\n";
            break;
        } else {
            cout << "[Loi] Lua chon khong hop le.\n";
        }
    }
}

// ==========================================
// 6. CHỨC NĂNG ADMIN
// ==========================================
string getToday() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", ltm);
    return string(buf);
}

struct ConsoleUtf8 {
    ConsoleUtf8() { system("chcp 65001 > nul"); }
};
ConsoleUtf8 consoleUtf8;

class AdminManager {
private:
    static void printSuccess(const string& msg) {
        cout << "[Thanh cong] " << msg << "\n";
    }

    static void printError(const string& msg) {
        cout << "[Loi] " << msg << "\n";
    }

    static void printTitle(const string& title) {
        cout << "\n--- " << title << " ---\n";
    }

    static void pause() {
        cout << "\nNhan Enter de quay lai menu...";
        while (_getch() != 13) {}
    }

    static string trim(const string& s) {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == string::npos) return "";
        size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    }

    static string readLine() {
        string s;
        getline(cin, s);
        return trim(s);
    }

    static bool isAllDigits(const string& s) {
        if (s.empty()) return false;
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] < '0' || s[i] > '9') return false;
        }
        return true;
    }

    //Tai khoan bi khoa khi ton tai file [ID]_lock.txt
    static bool isLocked(const string& id) {
        ifstream in((id + "_lock.txt").c_str());
        return in.good();
    }

public:
    //a. Xem danh sach tai khoan
    static void viewAccounts(LinkedList<Card>& cardList) {
        cout<<"DANH SACH TAI KHOAN\n";
        Node<Card>* cur = cardList.getHead();
        if (!cur) {
            cout<<"Danh sach the tu dang trong!";
            return;
        }
        cout << left << setw(6) << "STT" << setw(18) << "ID" << "PIN\n";
        cout << string(34, '-') << "\n";
        int stt = 1;
        while (cur) {
            cout << left << setw(6) << stt << setw(18) << cur->data.id
                 << cur->data.pin << "\n";
            cur = cur->next;
            stt++;
        }
        cout << string(34, '-') << "\n";
        cout << "Tong so tai khoan: " << stt - 1 << "\n";
    }

    //b. Them tai khoan:
    static void addAccount(LinkedList<Card>& cardList) {
        cout<<"THEM TAI KHOAN\n";

        cout << "Nhap ma so tai khoan moi (14 chu so): ";
        string id = readLine();
        if (id.size() != 14 || !isAllDigits(id)) {
            cout<<"ID phai gom dung 14 chu so!";
            return;
        }
        if (cardList.find(id) != nullptr) {
            cout<<"ID da ton tai!";
            return;
        }

        cout << "Nhap ten tai khoan: ";
        string name = readLine();
        if (name.empty()) {
            cout<<"Ten tai khoan khong duoc de trong!";
            return;
        }

        cout << "Nhap so CCCD (12 chu so): ";
        string cccd = readLine();
        if (cccd.size() != 12 || !isAllDigits(cccd)) {
            cout<<"So CCCD phai gom dung 12 chu so!";
            return;
        }

        cout << "Nhap so du ban dau (VND, so nguyen >= 0): ";
        string balanceStr = readLine();
        if (!isAllDigits(balanceStr) || balanceStr.size() > 12) {
            cout<<"So du khong hop le (chi nhap chu so, toi da 12 chu so)!";
            return;
        }
        double balance = stod(balanceStr);

        //Them vao danh sach lien ket (bo nho), ghi lai TheTu.txt, tao file tai khoan va lich su
        cardList.insert(Card(id, "123456"));
        SystemManager::saveTheTuToFile(cardList);
        SystemManager::createNewAccountFiles(id, name, balance, "VND", getToday(), cccd);

        cout<<"Da them tai khoan " + id + " (Pin mac dinh: 123456).";
    }

    //c. Xoa tai khoan theo ID: xoa the, xoa file [ID].txt, cap nhat TheTu.txt
    static void deleteAccount(LinkedList<Card>& cardList) {
        cout<<"XOA TAI KHOAN\n";

        cout << "Nhap ID can xoa: ";
        string id = readLine();
        if (cardList.find(id) == nullptr) {
            cout<<"Tai khoan khong ton tai!";
            return;
        }

        cout << "Ban chac chan muon xoa tai khoan nay? (y/n): ";
        string confirm = readLine();
        if (confirm != "y" && confirm != "Y") {
            cout << "Da huy thao tac xoa.\n";
            return;
        }

        if (SystemManager::deleteAccount(id, cardList)) {
            cout<<"Da xoa tai khoan " + id + ".";
        } else {
            cout<<"Xoa tai khoan khong thanh cong!";
        }
    }

    //d. Mo khoa tai khoan
    static void unlockAccount(LinkedList<Card>& cardList) {
        cout<<"MO KHOA TAI KHOAN\n";

        vector<string> lockedIds;
        Node<Card>* cur = cardList.getHead();
        while (cur) {
            if (isLocked(cur->data.id)) lockedIds.push_back(cur->data.id);
            cur = cur->next;
        }
        if (lockedIds.empty()) {
            cout<<"Hien khong co tai khoan nao bi khoa!";
            return;
        }
        cout << "Cac tai khoan dang bi khoa:\n";
        for (size_t i = 0; i < lockedIds.size(); ++i) {
            cout << "  " << i + 1 << ". " << lockedIds[i] << "\n";
        }

        cout << "Nhap ID can mo khoa: ";
        string id = readLine();
        if (cardList.find(id) == nullptr) {
            cout<<"Tai khoan khong ton tai!";
            return;
        }
        if (!isLocked(id)) {
            cout<<"Tai khoan nay khong bi khoa!";
            return;
        }

        if (SystemManager::unlockAccount(id)) {
            cout<<"Da mo khoa tai khoan " + id + ".";
        } else {
            cout<<"Khong the mo khoa tai khoan!";
        }
    }

    static void showMenu() {
        cout<<"\n************ MENU ************\n";
        cout<<"      1. Xem danh sach tai khoan\n";
        cout<<"      2. Them tai khoan\n";
        cout<<"      3. Xoa tai khoan\n";
        cout<<"      4. Mo khoa tai khoan\n";
        cout<<"      5. Thoat\n";
        
    }

    // Vong lap menu Admin
    static void run(LinkedList<Card>& cardList) {
        cin.ignore(1000, '\n'); // bo ky tu xuong dong con lai sau cin >> user trong main
        string choice;
        do {
            system("cls");
            showMenu();
            choice = readLine();
            if (choice == "1") viewAccounts(cardList);
            else if (choice == "2") addAccount(cardList);
            else if (choice == "3") deleteAccount(cardList);
            else if (choice == "4") unlockAccount(cardList);
            else if (choice == "5") {
                cout << "Dang xuat Admin!\n";
                continue;
            }
            else
                cout<<"Lua chon khong hop le! Vui long chon lai.";
            pause();
        } while (choice != "5");
    }
};

void adminMenuMoi(LinkedList<Card>& cardList) {
    AdminManager::run(cardList);
}

#define adminMenu adminMenuMoi

// ==========================================
// 7. MENU USER
// ==========================================
void userMenu(string id, string pin, LinkedList<Card>& cardList) {
    UserSession session(id, pin, cardList);
    if (!session.login()) return;
    while (true) {
        cout << "\n**********MENU**********\n";
        cout << "1. Xem thong tin tai khoan\n";
        cout << "2. Rut tien\n";
        cout << "3. Chuyen tien\n";
        cout << "4. Xem noi dung giao dich\n";
        cout << "5. Doi ma Pin\n";
        cout << "6. Thoat\n";
        int ch; cin >> ch;
        switch (ch) {
            case 1: session.viewAccountInfo();break;
            case 2: session.withdraw(); break;
            case 3: session.transfer(); break;
            case 4: session.viewTransactionHistory(); break;
            case 5: session.changePin(); break;
            case 6: cout << "Dang xuat User\n"; return;
            default: cout << "[Loi] Lua chon khong hop le.\n"; break;
        }
        cout << "\nNhan Enter de quay lai menu User...";
        cin.ignore(1000, '\n');
        while (_getch() != 13) {}
    }
}

// ==========================================
// 8. MAIN
// ==========================================
int main() {
    LinkedList<Card> cardList = SystemManager::loadTheTu();
    int choice;
    do {
        cout << "\n*************************************\n";
        cout << "\n*   CHUONG TRINH MO PHONG MAY ATM   *\n";
        cout << "\n*************************************\n";
        cout << "1. Dang nhap Admin\n";
        cout << "2. Dang nhap User\n";
        cout << "3. Thoat chuong trinh\n";
        cin >> choice;
        if (choice == 1) {
            string user, pass;
            cout <<"\n*********************\n";
            cout <<"\n*  DANG NHAP ADMIN  *\n";
            cout <<"\n*********************\n";
            cout << "Ten dang nhap: ";
            cin >> user;
            cout << "Password: ";
            pass = SystemManager::inputHiddenPassword();
            if (SystemManager::authenticateAdmin(user, pass)) {
                cout << "[Thanh cong] Dang nhap Admin thanh cong!\n";
                adminMenu(cardList);
            } else {
                cout << "[Loi] Sai thong tin dang nhap Admin!\n";
            }
        } else if (choice == 2) {
            string id;
            cout << "\n********************\n";
            cout << "\n*  DANG NHAP USER  *\n";
            cout << "\n********************\n";
            cout << "ID: ";
            cin >> id;
            cout << "Pin: ";
            string pin = SystemManager::inputHiddenPassword();
            userMenu(id, pin, cardList);
        } else if (choice == 3) {
            cout << "Cam on ban da su dung he thong ATM!\n";
        } else {
            cout << "Lua chon khong hop le! Vui long chon lai.\n";
        }
    } while (choice != 3);
    return 0;
}