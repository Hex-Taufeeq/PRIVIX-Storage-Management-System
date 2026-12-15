#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <regex>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
#include <limits>
#include <random>
#include <thread>
#include <chrono>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#else
#include <openssl/evp.h>
#endif

using namespace std;

#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <string>

class ConsoleUI {
public:
    // Windows console mein colors enable karne ke liye
    static void initConsole();

    // Screen clear aur pause
    static void clearScreen();
    static void pauseScreen();

    // Hacker-style colored print functions
    static void printGreen(const string& text, bool newLine = true);
    static void printCyan(const string& text, bool newLine = true);
    static void printYellow(const string& text, bool newLine = true);
    static void printRed(const string& text, bool newLine = true);
    static void printBoldWhite(const string& text, bool newLine = true);

    // Cyber UI components
    static void printLogoBanner();
    static void printSectionHeader(const string& title);
    static void showLoadingBar(const string& taskName);
};

#endif

#include <iostream>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

// ANSI Color Codes (Cyber / Hacker Theme)
const string RESET       = "\033[0m";
const string NEON_GREEN  = "\033[1;32m";
const string CYBER_CYAN  = "\033[1;36m";
const string WARN_YELLOW = "\033[1;33m";
const string ALERT_RED   = "\033[1;31m";
const string BOLD_WHITE  = "\033[1;37m";

void ConsoleUI::initConsole() {
#ifdef _WIN32
    // Dev-C++ Windows console mein ANSI colors enable karna
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

void ConsoleUI::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void ConsoleUI::pauseScreen() {
    cout << "\n" << CYBER_CYAN << "[SYSTEM] Press Enter to continue..." << RESET;
    string ignored; getline(cin, ignored);
}

void ConsoleUI::printGreen(const string& text, bool newLine) {
    cout << NEON_GREEN << text << RESET << (newLine ? "\n" : "");
}

void ConsoleUI::printCyan(const string& text, bool newLine) {
    cout << CYBER_CYAN << text << RESET << (newLine ? "\n" : "");
}

void ConsoleUI::printYellow(const string& text, bool newLine) {
    cout << WARN_YELLOW << text << RESET << (newLine ? "\n" : "");
}

void ConsoleUI::printRed(const string& text, bool newLine) {
    cout << ALERT_RED << text << RESET << (newLine ? "\n" : "");
}

void ConsoleUI::printBoldWhite(const string& text, bool newLine) {
    cout << BOLD_WHITE << text << RESET << (newLine ? "\n" : "");
}

void ConsoleUI::printLogoBanner() {
    clearScreen();
    printGreen("==================================================================");
    printGreen("   ____  ____  _____     _______  __");
    printGreen("  |  _ \\|  _ \\|_ _\\ \\   / /_ _\\ \\/ /");
    printGreen("  | |_) | |_) || | \\ \\ / / | | \\  / ");
    printGreen("  |  __/|  _ < | |  \\ V /  | | /  \\ ");
    printGreen("  |_|   |_| \\_\\___|  \\_/  |___/_/\\_\\   [v2.0 SECURE SHELL]");
    printGreen("==================================================================");
    printCyan ("        SECURE PERSONAL CLOUD FILE MANAGEMENT SYSTEM");
    printYellow("          \"Your Files, Your Privacy, Your Security.\"");
    printGreen("==================================================================\n");
}

void ConsoleUI::printSectionHeader(const string& title) {
    printCyan("\n+----------------------------------------------------------------+");
    printCyan("|  >> " + title);
    printCyan("+----------------------------------------------------------------+");
}

void ConsoleUI::showLoadingBar(const string& taskName) {
    cout << CYBER_CYAN << "[*] " << taskName << " " << NEON_GREEN;
    for (int i = 0; i < 20; i++) {
        cout << "#";
        cout.flush();
#ifdef _WIN32
        Sleep(25);
#endif
    }
    cout << " [OK]" << RESET << "\n";
}


// Helper function taake Dev-C++ mein to_string ka error na aaye
// All interactive input is line-based; 0 or BACK cancels the current operation.
struct InputCancelled {};
bool isBack(const string& s) {
    auto first=s.find_first_not_of(" \t\r");
    if(first==string::npos) return false;
    auto t=s.substr(first,s.find_last_not_of(" \t\r")-first+1);
    for(char& c:t) if(c>='a'&&c<='z') c=char(c-'a'+'A');
    return t=="0" || t=="BACK";
}
bool readText(string& value) {
    cout << " [0/BACK to cancel]: ";
    return bool(getline(cin,value)) && !isBack(value);
}
template<class Valid>
bool readNumber(int& value, Valid valid) {
    for(;;) {
        string line; if(!readText(line)) return false;
        istringstream in(line); int n; char extra;
        if(in>>n && !(in>>extra) && valid(n)) {value=n;return true;}
        ConsoleUI::printRed("Invalid selection or access denied. Try again.");
        cout << "Enter number";
    }
}
// Menu input treats 0 as the existing Back/Logout/Exit command.
bool readMenu(int& value,int max) {
    for(;;) {
        string line; if(!getline(cin,line)) return false;
        if(isBack(line)){value=0;return true;}
        istringstream in(line); int n; char extra;
        if(in>>n && !(in>>extra) && n>=1 && n<=max){value=n;return true;}
        ConsoleUI::printRed("Invalid menu choice. Try again.");
        cout<<"Choice (0 to go back): ";
    }
}

string numToStr(int num) {
    stringstream ss;
    ss << num;
    return ss.str();
}

// --- EMAIL & PASSWORD VALIDATION FUNCTIONS ---
string lower(string s) { for(char &c:s) c=static_cast<char>(tolower(static_cast<unsigned char>(c))); return s; }
bool isValidEmail(string email) {
    static const regex pattern(R"(^[A-Za-z0-9_+%-]+(\.[A-Za-z0-9_+%-]+)*@[A-Za-z0-9]([A-Za-z0-9-]*[A-Za-z0-9])?(\.[A-Za-z0-9]([A-Za-z0-9-]*[A-Za-z0-9])?)*\.(com|org|net|edu|gov|pk|io|co|uk|info|me)$)", regex::icase);
    return email.size() <= 254 && regex_match(email,pattern);
}
string hashPassword(const string& pass, const string& salt) {
    unsigned char out[32];
#ifdef _WIN32
    BCRYPT_ALG_HANDLE h = NULL;
    if(BCryptOpenAlgorithmProvider(&h,BCRYPT_SHA256_ALGORITHM,NULL,BCRYPT_ALG_HANDLE_HMAC_FLAG)<0) throw runtime_error("Crypto unavailable");
    NTSTATUS status=BCryptDeriveKeyPBKDF2(h,(PUCHAR)pass.data(),(ULONG)pass.size(),(PUCHAR)salt.data(),(ULONG)salt.size(),600000,out,32,0);
    BCryptCloseAlgorithmProvider(h,0);
    if(status<0) throw runtime_error("Password hashing failed");
#else
    if(!PKCS5_PBKDF2_HMAC(pass.data(),pass.size(),(const unsigned char*)salt.data(),salt.size(),600000,EVP_sha256(),32,out)) throw runtime_error("Password hashing failed");
#endif
    ostringstream ss; ss<<salt<<":"<<hex<<setfill('0'); for(auto c:out) ss<<setw(2)<<(int)c; return ss.str();
}
string newPassword(const string& pass) {
    unsigned char bytes[16];
#ifdef _WIN32
    if(BCryptGenRandom(NULL,bytes,16,BCRYPT_USE_SYSTEM_PREFERRED_RNG)<0) throw runtime_error("Random generator failed");
#else
    random_device rd; for(auto &c:bytes)c=rd();
#endif
    ostringstream ss; ss<<hex<<setfill('0'); for(auto c:bytes)ss<<setw(2)<<(int)c; return hashPassword(pass,ss.str());
}
bool isValidPassword(string pass) {
    if (pass.length() < 8) return false;

    bool hasUpper = false;
    bool hasLower = false;
    bool hasDigit = false;

    for (int i = 0; i < (int)pass.length(); i++) {
        if (pass[i] >= 'A' && pass[i] <= 'Z') hasUpper = true;
        else if (pass[i] >= 'a' && pass[i] <= 'z') hasLower = true;
        else if (pass[i] >= '0' && pass[i] <= '9') hasDigit = true;
    }

    return (hasUpper && hasLower && hasDigit);
}

// --- SIMPLE OOP CLASSES ---
class Account {
protected:
    int id;
    string name;
    string email;
    string password;

public:
    Account() {
        id = 0; name = ""; email = ""; password = "";
    }
    Account(int _id, string _name, string _email, string _pass) {
        id = _id; name = _name; email = _email; password = _pass;
    }
    int getId() { return id; }
    string getName() { return name; }
    string getEmail() { return email; }
    string getPassword() { return password; }
    void setPassword(string newPass) { password = newPassword(newPass); }
    bool checkPassword(string pass) { return password.size()==97 && password[32]==':' && hashPassword(pass,password.substr(0,32)) == password; }
};

class User : public Account {
private:
    bool isLocked;
    int failedAttempts;
    double usedStorageMB;

public:
    User() : Account() {
        isLocked = false; failedAttempts = 0; usedStorageMB = 0.0;
    }
    User(int _id, string _name, string _email, string _pass, bool _locked = false, double _storage = 0.0)
        : Account(_id, _name, _email, _pass) {
        isLocked = _locked; failedAttempts = 0; usedStorageMB = _storage;
    }
    bool getLocked() { return isLocked; }
    int getAttempts() { return failedAttempts; }
    void setAttempts(int n) { failedAttempts=n; }
    void recordFailedAttempt() {
        failedAttempts++;
        if (failedAttempts >= 3) isLocked = true;
    }
    void resetAttempts() { failedAttempts = 0; }
    void unlockAccount() { isLocked = false; failedAttempts = 0; }
    double getUsedStorage() { return usedStorageMB; }
    void addStorage(double mb) { usedStorageMB += mb; }
    void freeStorage(double mb) {
        usedStorageMB -= mb;
        if (usedStorageMB < 0) usedStorageMB = 0;
    }
};

class Admin : public Account {
public:
    Admin() : Account() {}
    Admin(int id, string n, string e, string p):Account(id,n,e,p) {}
};

class Folder {
public:
    int folderId;
    int userId;
    string folderName;

    Folder() { folderId = 0; userId = 0; folderName = ""; }
    Folder(int fId, int uId, string fName) {
        folderId = fId; userId = uId; folderName = fName;
    }
};

class FileItem {
public:
    int fileId;
    int folderId;
    int userId;
    string fileName;
    double fileSizeMB;
    bool isDeleted;

    FileItem() {
        fileId = 0; folderId = 0; userId = 0; fileName = ""; fileSizeMB = 0.0; isDeleted = false;
    }
    FileItem(int id, int fId, int uId, string name, double size, bool del = false) {
        fileId = id; folderId = fId; userId = uId; fileName = name; fileSizeMB = size; isDeleted = del;
    }
};

// Branch 2: File Sharing Class
class ShareRecord {
public:
    int shareId;
    int fileId;
    int ownerId;
    int sharedWithUserId;
    string permission; // "VIEW" or "EDIT"

    ShareRecord() {
        shareId = 0; fileId = 0; ownerId = 0; sharedWithUserId = 0; permission = "VIEW";
    }
    ShareRecord(int sId, int fId, int oId, int targetId, string perm) {
        shareId = sId; fileId = fId; ownerId = oId; sharedWithUserId = targetId; permission = perm;
    }
};

// --- SIMPLE ARRAYS ---
User users[50];
int userCount = 0;

Folder folders[100];
int folderCount = 0;

FileItem files[200];
int fileCount = 0;

ShareRecord shares[200];
int shareCount = 0;

Admin admins[50]; int adminCount=0;
namespace fs = std::filesystem;
fs::path drivePath;
int nextFileId=1001;
string dbPath(const string& name) { return (drivePath/name).string(); }
void addLog(string action) {
    ofstream log(dbPath("logs.txt"),ios::app); if(!log) throw runtime_error("Cannot open audit log"); log<<action<<"\n"; if(!log) throw runtime_error("Audit log write failed");
}
bool identical(const fs::path& a,const fs::path& b);
void saveDataToFiles() {
    auto temp=drivePath/"database.tmp"; auto dest=drivePath/"database.txt";
    if(fs::exists(dest)) {
        const auto backup=drivePath/"database.previous.txt";
        const auto staged=drivePath/("database.backup."+to_string(random_device{}())+".tmp");
        try {
            // Avoid copy_file(overwrite_existing) on Google Drive virtual filesystems.
            if(fs::exists(staged)) throw runtime_error("Backup temporary name collision; retry");
            ifstream source(dest,ios::binary);
            ofstream target(staged,ios::binary|ios::trunc);
            if(!source||!target) throw runtime_error("Cannot open database backup streams");
            char buffer[65536];
            while(source.read(buffer,sizeof buffer)||source.gcount()>0) target.write(buffer,source.gcount());
            target.close(); source.close();
            if(source.bad()||!target||!identical(dest,staged)) throw runtime_error("Database backup verification failed");
#ifdef _WIN32
            if(!MoveFileExW(staged.c_str(),backup.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) {
                // Some virtual drives reject replacing an existing file. Keep a verified version instead.
                auto version=staged; version.replace_extension(".bak");
                if(!MoveFileExW(staged.c_str(),version.c_str(),MOVEFILE_WRITE_THROUGH))
                    throw runtime_error("Cannot publish verified database backup; Windows error "+to_string(GetLastError()));
                ConsoleUI::printYellow("Drive refused backup replacement; saved versioned backup: "+version.filename().string());
            }
#else
            fs::rename(staged,backup);
#endif
        } catch(...) {
            // Retain staged data for diagnosis; never overwrite the live database on backup failure.
            throw;
        }
    }
    ofstream o(temp); if(!o) throw runtime_error("Drive unavailable; database not saved");
    o<<"PRIVIX3 "<<nextFileId<<"\n"<<adminCount<<"\n";
    for(int i=0;i<adminCount;i++) o<<admins[i].getId()<<' '<<quoted(admins[i].getName())<<' '<<quoted(admins[i].getEmail())<<' '<<quoted(admins[i].getPassword())<<'\n';
    o<<userCount<<'\n'<<setprecision(17);
    for(int i=0;i<userCount;i++) o<<users[i].getId()<<' '<<quoted(users[i].getName())<<' '<<quoted(users[i].getEmail())<<' '<<quoted(users[i].getPassword())<<' '<<users[i].getLocked()<<' '<<users[i].getUsedStorage()<<' '<<users[i].getAttempts()<<'\n';
    o<<folderCount<<'\n'; for(int i=0;i<folderCount;i++) o<<folders[i].folderId<<' '<<folders[i].userId<<' '<<quoted(folders[i].folderName)<<'\n';
    o<<fileCount<<'\n'; for(int i=0;i<fileCount;i++) o<<files[i].fileId<<' '<<files[i].folderId<<' '<<files[i].userId<<' '<<files[i].fileSizeMB<<' '<<files[i].isDeleted<<' '<<quoted(files[i].fileName)<<'\n';
    o<<shareCount<<'\n'; for(int i=0;i<shareCount;i++) o<<shares[i].shareId<<' '<<shares[i].fileId<<' '<<shares[i].ownerId<<' '<<shares[i].sharedWithUserId<<' '<<quoted(shares[i].permission)<<'\n';
    o.close(); if(!o) throw runtime_error("Database write failed");
#ifdef _WIN32
    if(!MoveFileExW(temp.c_str(),dest.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) throw runtime_error("Database replacement failed");
#else
    fs::rename(temp,dest);
#endif
}
bool validName(const string& n);
void migrateVaults();
void loadDataFromFiles() {
    ifstream config("drive_path.txt"); string path; getline(config,path);
    while(true) {
        error_code ec;
        if(!path.empty() && fs::is_directory(fs::path(path),ec) && !ec) break;
        if(!path.empty()) ConsoleUI::printRed("Directory not found. Try again.");
        cout << "Enter existing Google Drive folder path (or 0/BACK to exit): ";
        if(!getline(cin,path)||isBack(path)) throw InputCancelled{};
        if(path.size()>1 && path.front()=='"' && path.back()=='"') path=path.substr(1,path.size()-2);
    }
    drivePath=fs::canonical(fs::path(path));
    fs::create_directories(drivePath/"payloads");
    ofstream cfg("drive_path.txt"); cfg<<path; cfg.close();
    if(!fs::exists(drivePath/"database.txt")) {
        if(fs::exists(drivePath/"Vaults")||fs::exists(drivePath/"database.previous.txt"))throw runtime_error("Database missing; restore backup before continuing");
        string pass; cout<<"First run: create root admin password (8+ characters, upper, lower, number): "; if(!readText(pass))throw InputCancelled{};
        while(!isValidPassword(pass)){cout<<"Weak password. Try again: ";if(!readText(pass))throw InputCancelled{};}
        admins[0]=Admin(1,"Root Admin","admin@privix.com",newPassword(pass)); adminCount=1; saveDataToFiles(); migrateVaults(); return;
    }
    ifstream in(dbPath("database.txt")); string magic; in>>magic>>nextFileId;
    auto count=[&](int& n,int max){ if(!(in>>n)||n<0||n>max) throw runtime_error("Invalid database count"); };
    if(magic!="PRIVIX3"||nextFileId<1001) throw runtime_error("Invalid database format");
    count(adminCount,50); if(!adminCount) throw runtime_error("Missing admin");
    for(int i=0;i<adminCount;i++){int id=0;string n,e,p;in>>id>>quoted(n)>>quoted(e)>>quoted(p);admins[i]=Admin(id,n,e,p);}
    count(userCount,50); for(int i=0;i<userCount;i++){int id=0,a=0;bool l=false;double z=0;string n,e,p;in>>id>>quoted(n)>>quoted(e)>>quoted(p)>>l>>z>>a; users[i]=User(id,n,e,p,l,z);users[i].setAttempts(a);}
    count(folderCount,100);for(int i=0;i<folderCount;i++)in>>folders[i].folderId>>folders[i].userId>>quoted(folders[i].folderName);
    count(fileCount,200);for(int i=0;i<fileCount;i++)in>>files[i].fileId>>files[i].folderId>>files[i].userId>>files[i].fileSizeMB>>files[i].isDeleted>>quoted(files[i].fileName);
    count(shareCount,200);for(int i=0;i<shareCount;i++)in>>shares[i].shareId>>shares[i].fileId>>shares[i].ownerId>>shares[i].sharedWithUserId>>quoted(shares[i].permission);
    if(!in)throw runtime_error("Database corrupted or incomplete");
    migrateVaults();
}
void syncToGoogleDrive(string ownerName,int uid) {
    (void)uid; saveDataToFiles(); addLog("[DRIVE] Saved by "+ownerName);
    ConsoleUI::printGreen("Saved to Drive folder: "+drivePath.string()); ConsoleUI::printYellow("Check Google Drive Desktop for online sync status."); ConsoleUI::pauseScreen();
}
bool validName(const string& n) {
    if(n.empty()||n.size()>150||n.front()==' '||n.back()==' '||n.back()=='.'||n.find_first_of("/\\:*?\"<>|")!=string::npos)return false;
    for(unsigned char c:n)if(c<32||c==127)return false;
    string base=lower(n.substr(0,n.find('.')));
    while(!base.empty()&&base.back()==' ')base.pop_back();
    if(base=="con"||base=="prn"||base=="aux"||base=="nul"||base=="recycle_bin"||base=="conin$"||base=="conout$")return false;
    if(base.size()==4&&(base.substr(0,3)=="com"||base.substr(0,3)=="lpt")&&base[3]>='0'&&base[3]<='9')return false;
    return true;
}
bool folderNameOK(int uid,const string& n,int except=-1){if(!validName(n))return false;for(int i=0;i<folderCount;i++)if(folders[i].userId==uid&&folders[i].folderId!=except&&lower(folders[i].folderName)==lower(n))return false;return true;}
bool fileNameOK(int fid,const string& n,int except=-1){if(!validName(n))return false;for(int i=0;i<fileCount;i++)if(files[i].folderId==fid&&files[i].fileId!=except&&lower(files[i].fileName)==lower(n))return false;return true;}
bool emailUsed(string e){for(int i=0;i<userCount;i++)if(lower(users[i].getEmail())==lower(e))return true;for(int i=0;i<adminCount;i++)if(lower(admins[i].getEmail())==lower(e))return true;return false;}
// Private-by-application storage. Drive account owner can still read plaintext.
fs::path safeVaultPath(const fs::path& p) {
    auto rel=p.lexically_relative(drivePath);
    if(rel.empty()||rel.is_absolute())throw runtime_error("Invalid vault location");
    auto cur=drivePath;
    for(const auto& part:rel){
        if(part==".."||part==".")throw runtime_error("Unsafe vault path");
        cur/=part;
        error_code ec; auto st=fs::symlink_status(cur,ec);
        if(fs::is_symlink(st))throw runtime_error("Links not allowed in vault");
#ifdef _WIN32
        DWORD attr=GetFileAttributesW(cur.c_str());
        if(attr!=INVALID_FILE_ATTRIBUTES&&(attr&FILE_ATTRIBUTE_REPARSE_POINT))throw runtime_error("Reparse points not allowed in vault");
#endif
    }
    return p;
}
fs::path userVault(int uid){return safeVaultPath(drivePath/"Vaults"/("USER_"+numToStr(uid)));}
fs::path folderPath(const Folder& f){if(!validName(f.folderName))throw runtime_error("Invalid stored folder name");return safeVaultPath(userVault(f.userId)/f.folderName);}
fs::path filePath(const FileItem& f){
    if(!validName(f.fileName))throw runtime_error("Invalid stored file name");
    for(int i=0;i<folderCount;i++)if(folders[i].folderId==f.folderId&&folders[i].userId==f.userId){
        if(f.isDeleted)return safeVaultPath(userVault(f.userId)/"Recycle_Bin"/numToStr(f.fileId)/f.fileName);
        return safeVaultPath(folderPath(folders[i])/f.fileName);
    }
    throw runtime_error("File owner/folder mismatch");
}
fs::path payload(int id){for(int i=0;i<fileCount;i++)if(files[i].fileId==id)return filePath(files[i]);throw runtime_error("File record missing");}
// Compare actual binary bytes, not virtual-drive metadata alone.
string verifyContents(const fs::path& a,const fs::path& b){
    ifstream x(a,ios::binary),y(b,ios::binary);
    if(!x) return "Cannot open source for verification";
    if(!y) return "Cannot open destination for verification";
    char u[65536],v[65536];
    while(true){
        x.read(u,sizeof u); y.read(v,sizeof v);
        auto nx=x.gcount(),ny=y.gcount();
        if(x.bad()||y.bad()||(x.fail()&&!x.eof())||(y.fail()&&!y.eof())) return "Binary read failed";
        if(nx!=ny) return "File length mismatch during read-back";
        if(!equal(u,u+nx,v)) return "File content mismatch";
        if(x.eof()&&y.eof()) return "";
        if(x.eof()!=y.eof()) return "Unexpected end of file";
    }
}
bool identical(const fs::path& a,const fs::path& b){return verifyContents(a,b).empty();}
void copyVerified(const fs::path& src,const fs::path& dest){
    if(fs::exists(dest))throw runtime_error("Destination already exists");
    // Stage under a unique name; never overwrite an existing user file.
    auto tmp=dest.parent_path()/(".privix-transfer-"+to_string(random_device{}())+".tmp");
    if(fs::exists(tmp))throw runtime_error("Temporary file collision; retry");
    try{
        ifstream in(src,ios::binary);
        if(!in)throw runtime_error("Cannot open source file");
        ofstream out(tmp,ios::binary|ios::trunc);
        if(!out)throw runtime_error("Cannot create temporary vault file");
        char buffer[65536];
        while(in.read(buffer,sizeof buffer)||in.gcount()>0){
            out.write(buffer,in.gcount());
            if(!out)throw runtime_error("Vault write failed");
        }
        if(in.bad()||!in.eof())throw runtime_error("Source read failed");
        out.flush();out.close();in.close();
        if(!out)throw runtime_error("Vault flush or close failed");
        string reason;
        for(int attempt=0;attempt<5;attempt++){
            reason=verifyContents(src,tmp);
            if(reason.empty())break;
            this_thread::sleep_for(chrono::milliseconds(350));
        }
        if(!reason.empty())throw runtime_error("Copy verification failed: "+reason);
        if(fs::exists(dest))throw runtime_error("Destination appeared during transfer");
#ifdef _WIN32
        if(!MoveFileExW(tmp.c_str(),dest.c_str(),MOVEFILE_WRITE_THROUGH))
            throw runtime_error("Cannot publish vault file; Windows error "+to_string(GetLastError()));
#else
        fs::rename(tmp,dest);
#endif
        for(int attempt=0;attempt<5;attempt++){
            reason=verifyContents(src,dest);
            if(reason.empty())return;
            this_thread::sleep_for(chrono::milliseconds(350));
        }
        // Preserve both copies if final publication cannot be verified.
        throw runtime_error("Final vault verification failed: "+reason+"; destination retained for inspection");
    }catch(...){error_code ec;fs::remove(tmp,ec);throw;}
}
void migrateVaults(){
    bool legacy=!fs::exists(drivePath/"vault_layout_v1.txt");
    for(int i=0;i<userCount;i++)fs::create_directories(safeVaultPath(userVault(users[i].getId())/"Recycle_Bin"));
    for(int i=0;i<folderCount;i++)fs::create_directories(folderPath(folders[i]));
    for(int i=0;i<fileCount;i++){
        auto dest=filePath(files[i]);auto old=drivePath/"payloads"/(numToStr(files[i].fileId)+".bin");
        if(legacy&&!fs::exists(dest)&&fs::exists(old)){
            fs::create_directories(dest.parent_path());copyVerified(old,dest);
            if(!identical(old,dest))throw runtime_error("Legacy migration verification failed");
        }
        if(!fs::is_regular_file(dest))throw runtime_error("Missing vault file: "+files[i].fileName);
    }
    if(legacy){ofstream marker(drivePath/"vault_layout_v1.txt");marker<<"Migrated; legacy payloads retained as backups\n";marker.close();if(!marker)throw runtime_error("Cannot save migration marker");}
}
void renameStored(FileItem& f,const string& n){
    auto old=filePath(f);FileItem revised=f;revised.fileName=n;auto dest=filePath(revised);
    if(old==dest)return;
    if(fs::exists(dest))throw runtime_error("Destination already exists");
    fs::rename(old,dest);auto previous=f;f=revised;try{saveDataToFiles();}catch(...){f=previous;fs::rename(dest,old);throw;}
}
void downloadFile(FileItem& f){
    string dest;
    while(cout<<"Destination file path (must not exist, 0/BACK to cancel): " && getline(cin,dest)&&!isBack(dest)){
        try{auto src=filePath(f);auto d=fs::path(dest);if(dest.empty())throw runtime_error("Empty destination");auto parent=fs::canonical(fs::absolute(d).parent_path());d=parent/d.filename();auto rel=d.lexically_relative(drivePath);if(!rel.empty()&&*rel.begin()!="..")throw runtime_error("Cannot extract into database directory");copyVerified(src,d);ConsoleUI::printGreen("File downloaded and verified.");return;}catch(const exception& e){ConsoleUI::printRed(e.what());}
    }
}
// Helper: Calculate used storage in a specific folder
double getFolderUsedMB(int fId) {
    double total = 0.0;
    for (int i = 0; i < fileCount; i++) {
        if (files[i].folderId == fId) {
            total += files[i].fileSizeMB;
        }
    }
    return total;
}

void showAboutPrivix() {
    ConsoleUI::printLogoBanner();
    ConsoleUI::printSectionHeader("ABOUT PRIVIX");
    ConsoleUI::printCyan("PRIVIX - Privacy Beyond Protection");
    ConsoleUI::printBoldWhite("Cloud-Backed Digital Vault & Privacy Management System");
    ConsoleUI::printGreen("\n[ PROJECT OVERVIEW ]");
    cout << "PRIVIX is a privacy-focused digital vault developed using C++\n"
              << "and Object-Oriented Programming principles. It provides\n"
              << "individual user vaults, verified transfers and persistent\n"
              << "storage through Google Drive Desktop.\n";
    ConsoleUI::printGreen("\n[ OUR MISSION ]");
    cout << "To give users greater control over personal data through\n"
              << "reliable and accessible privacy-focused file management.\n";
    ConsoleUI::printCyan("\n[ CORE FEATURES ]");
    cout << " [+] Individual user vaults and application-level ownership\n"
              << " [+] Google Drive integration and verified file transfers\n"
              << " [+] Role-based access, password hashing and user lockout\n"
              << " [+] File and folder management, sharing and recycle bin\n"
              << " [+] Persistent database and structured exception handling\n";
    ConsoleUI::printYellow("\n[ TECHNOLOGY STACK ]");
    cout << " C++17 | OOP | Google Drive | Windows Cryptography API\n";
    ConsoleUI::printBoldWhite("\n[ DEVELOPMENT TEAM ]");
    cout << " 01. Taufeeq Afzal\n 02. Noor Zahra\n 03. Mishiam Farooq\n 04. Amna Tahir\n";
    ConsoleUI::printCyan("\n[ SYSTEM INFORMATION ]");
    cout << " Version: 2.0 | Category: Cybersecurity and Privacy | 2026\n";
    ConsoleUI::printGreen("\nYour Data. Your Vault. Your Control.");
    ConsoleUI::pauseScreen();
}

// [1] Create Folder
void createFolder(User& currentUser) {
    ConsoleUI::printSectionHeader("CREATE NEW FOLDER");
    string fName;
    cout << "Enter Folder Name: ";
    
    if(!readText(fName)) return;

    if(folderCount>=100){ConsoleUI::printRed("Folder capacity reached");return;}
    while(!folderNameOK(currentUser.getId(),fName)||fs::exists(safeVaultPath(userVault(currentUser.getId())/fName))){if(isBack(fName))return;ConsoleUI::printRed("Invalid or duplicate name. Retry or 0/BACK");cout<<"Folder name";if(!readText(fName))return;}
    if(isBack(fName))return;
    int newFolderId = folderCount + 1;
    folders[folderCount] = Folder(newFolderId, currentUser.getId(), fName);
    fs::create_directories(folderPath(folders[folderCount]));
    folderCount++;
    saveDataToFiles();

    ConsoleUI::printGreen("[SUCCESS] Folder '" + fName + "' created! (ID: " + numToStr(newFolderId) + ")");
    ConsoleUI::pauseScreen();
}

// [2] View & Rename My Folders
void viewMyFolders(User& currentUser) {
    ConsoleUI::printSectionHeader("MY FOLDERS");
    bool found = false;
    for (int i = 0; i < folderCount; i++) {
        if (folders[i].userId == currentUser.getId()) {
            int used = (int)getFolderUsedMB(folders[i].folderId);
            ConsoleUI::printCyan("Folder ID: " + numToStr(folders[i].folderId) + " | " + folders[i].folderName +
                                 " (Used: " + numToStr(used) + " / 5120 MB)");
            found = true;
        }
    }
    if (!found) {
        ConsoleUI::printYellow("No folders found. Create a folder first!");
        ConsoleUI::pauseScreen();
        return;
    }

    cout << "\n[1] Rename Folder   [0] Back\nChoice: ";
    int opt=0;
    if(!readMenu(opt,1) || opt==0) return;
    if (opt == 1) {
        int targetId=-1;
        cout << "Enter Folder ID to rename: ";
        if(!readNumber(targetId,[&](int n){for(int i=0;i<folderCount;i++) if(folders[i].folderId==n && folders[i].userId==currentUser.getId()) return true; return false;})) return;
        for (int i = 0; i < folderCount; i++) {
            if (folders[i].folderId == targetId && folders[i].userId == currentUser.getId()) {
                string newName;
                cout << "Enter New Folder Name: ";
                
                if(!readText(newName)) return;
                if(!folderNameOK(currentUser.getId(),newName,targetId)){ConsoleUI::printRed("Invalid or duplicate folder name");break;}
                if(newName==folders[i].folderName)break;
                Folder revised=folders[i];revised.folderName=newName;
                if(fs::exists(folderPath(revised))){ConsoleUI::printRed("Destination exists");break;}
                auto previous=folders[i];fs::rename(folderPath(previous),folderPath(revised));
                folders[i]=revised;
                try{saveDataToFiles();}catch(...){folders[i]=previous;fs::rename(folderPath(revised),folderPath(previous));throw;}
                ConsoleUI::printGreen("[UPDATED] Folder renamed to '" + newName + "'!");
                break;
            }
        }
    }
    ConsoleUI::pauseScreen();
}

// [3] Upload File (Max 20 MB & 5 GB Folder Limit Check)
void uploadFile(User& currentUser,bool create=false) {
    ConsoleUI::printSectionHeader(create?"CREATE TEXT FILE":"TRANSFER TO VAULT");
    if(fileCount>=200){ConsoleUI::printRed("File capacity reached");return;}
    
    bool has=false;for(int i=0;i<folderCount;i++)if(folders[i].userId==currentUser.getId()){has=true;ConsoleUI::printCyan(numToStr(folders[i].folderId)+" | "+folders[i].folderName);}
    if(!has){ConsoleUI::printRed("Create a folder first");return;}
    int fid=-1;string line;
    while(cout<<"Folder ID (0/BACK to cancel): "&&getline(cin,line)){
        if(isBack(line))return;istringstream in(line);int id;char extra;
        if(in>>id&&!(in>>extra))for(int i=0;i<folderCount;i++)if(folders[i].folderId==id&&folders[i].userId==currentUser.getId())fid=id;
        if(fid!=-1)break;ConsoleUI::printRed("Invalid folder ID or access denied");
    }
    if(fid==-1)return;
    while(true){
        fs::path src;string name,content;double size=0;
        cout<<(create?"Text filename (.txt), 0/BACK to cancel: ":"Source file path (0/BACK to cancel): ");
        if(!getline(cin,line)||isBack(line))return;
        try{
            if(create){name=line;if(fs::path(name).extension()!=".txt")throw runtime_error("Use .txt extension");}
            else{
                if(line.size()>1&&line.front()=='"'&&line.back()=='"')line=line.substr(1,line.size()-2);
                if(fs::is_symlink(fs::symlink_status(fs::path(line))))throw runtime_error("Source links are not supported");src=fs::canonical(fs::path(line));if(!fs::is_regular_file(src))throw runtime_error("Not a regular file");
                auto rel=src.lexically_relative(drivePath);if(!rel.empty()&&*rel.begin()!="..")throw runtime_error("Cannot import from database directory");
                name=src.filename().string();size=fs::file_size(src)/1048576.0;
            }
            if(!fileNameOK(fid,name))throw runtime_error("Invalid or duplicate filename");
            if(create){cout<<"Enter text (one line): ";if(!readText(content))return;size=content.size()/1048576.0;}
            if(size>20||getFolderUsedMB(fid)+size>5120)throw runtime_error("Storage limit exceeded");
            FileItem f(nextFileId,fid,currentUser.getId(),name,size,false);auto dest=filePath(f);
            if(fs::exists(dest))throw runtime_error("Destination exists");
            if(create){ofstream out(dest,ios::binary);out<<content;out.close();if(!out)throw runtime_error("Text write failed");}
            else {copyVerified(src,dest);}
            files[fileCount++]=f;nextFileId++;currentUser.addStorage(size);
            // Save failure is fatal: never remove the source on an uncommitted transfer.
            try{saveDataToFiles();}catch(...){--fileCount;--nextFileId;currentUser.freeStorage(size);throw;}
            ConsoleUI::printGreen("[OK] Saved: "+name+" | ID: "+numToStr(f.fileId));
            ConsoleUI::printCyan("Vault location: "+dest.string());
            if(!create){
                ConsoleUI::printYellow("Local copy verified. Online sync is NOT verified by PRIVIX.");
                ConsoleUI::printYellow("Keep original unless you independently verified a recoverable backup. Close editors before removal.");
                cout<<"Type REMOVE only after verifying backup, or press Enter to keep original: ";
                if(getline(cin,line)&&line=="REMOVE"){
                    error_code ec;
                    if(identical(src,dest)&&fs::remove(src,ec)&&!ec)ConsoleUI::printGreen("Original removed; vault file retained.");
                    else ConsoleUI::printYellow("Original not removed; check source.");
                }
            }
            cout<<"Press Enter to continue...";getline(cin,line);return;
        }catch(const exception& e){ConsoleUI::printRed(string(e.what())+". Source retained; retry or 0/BACK.");}
    }
}

// [4] My Files: Search, Rename, Share & Move to Recycle Bin
void manageMyFiles(User& currentUser) {
    ConsoleUI::printSectionHeader("MY ACTIVE FILES");
    bool found = false;
    for (int i = 0; i < fileCount; i++) {
        if (files[i].userId == currentUser.getId() && !files[i].isDeleted) {
            ConsoleUI::printGreen("ID: " + numToStr(files[i].fileId) + " | " + files[i].fileName +
                                  " (" + numToStr((int)files[i].fileSizeMB) + " MB) | Folder ID: " + numToStr(files[i].folderId));
            found = true;
        }
    }
    if (!found) {
        ConsoleUI::printYellow("No active files found.");
        ConsoleUI::pauseScreen();
        return;
    }

    cout << "\n[1] Search File   [2] Rename File   [3] Share File with User   [4] Delete (Move to Bin)   [5] Download   [0] Back\nChoice: ";
    int opt=0;
    if(!readMenu(opt,5) || opt==0) return;

    if (opt == 1) {
        string keyword;
        cout << "Enter file name to search: ";
        
        if(!readText(keyword)) return;
        for (int i = 0; i < fileCount; i++) {
            if (files[i].userId == currentUser.getId() && !files[i].isDeleted && files[i].fileName.find(keyword) != string::npos) {
                ConsoleUI::printCyan("[MATCH] ID: " + numToStr(files[i].fileId) + " | " + files[i].fileName);
            }
        }
    } else if (opt == 2) {
        int renId=-1;
        cout << "Enter File ID to rename: ";
        if(!readNumber(renId,[&](int n){for(int i=0;i<fileCount;i++) if(files[i].fileId==n && files[i].userId==currentUser.getId() && files[i].isDeleted==false) return true; return false;})) return;
        for (int i = 0; i < fileCount; i++) {
            if (files[i].fileId == renId && files[i].userId == currentUser.getId() && !files[i].isDeleted) {
                string newName;
                cout << "Enter New File Name: ";
                
                if(!readText(newName)) return;
                if(!fileNameOK(files[i].folderId,newName,files[i].fileId)){ConsoleUI::printRed("Invalid or duplicate file name");break;}
                renameStored(files[i],newName);
                ConsoleUI::printGreen("[RENAMED] File updated to '" + newName + "'!");
                break;
            }
        }
    } else if (opt == 3) {
        int shareFileId=-1;
        string targetEmail;
        int permChoice=0;

        cout << "Enter File ID to share        : ";
        if(!readNumber(shareFileId,[&](int n){for(int i=0;i<fileCount;i++) if(files[i].fileId==n && files[i].userId==currentUser.getId() && files[i].isDeleted==false) return true; return false;})) return;

        bool ownsFile = false;
        for (int i = 0; i < fileCount; i++) {
            if (files[i].fileId == shareFileId && files[i].userId == currentUser.getId() && !files[i].isDeleted) {
                ownsFile = true;
                break;
            }
        }
        if (!ownsFile) {
            ConsoleUI::printRed("[ERROR] File not found in your active files!");
            ConsoleUI::pauseScreen();
            return;
        }

        cout << "Enter Recipient User Email    : ";
        if(!readText(targetEmail)) return;

        int recipientId = -1;
        string recipientName = "";
        for (int i = 0; i < userCount; i++) {
            if (lower(users[i].getEmail()) == lower(targetEmail) && users[i].getId() != currentUser.getId()) {
                recipientId = users[i].getId();
                recipientName = users[i].getName();
                break;
            }
        }
        if (recipientId == -1) {
            ConsoleUI::printRed("[ERROR] Recipient user email not found (or cannot share with yourself)!");
            ConsoleUI::pauseScreen();
            return;
        }

        cout << "Permission: [1] View Only   [2] Can Rename (Edit)\nSelect: ";
        if(!readNumber(permChoice,[](int n){return n==1||n==2;})) return;
        if(permChoice!=1&&permChoice!=2){ConsoleUI::printRed("Invalid permission");ConsoleUI::pauseScreen();return;}
        for(int i=0;i<shareCount;i++)if(shares[i].fileId==shareFileId&&shares[i].sharedWithUserId==recipientId){ConsoleUI::printRed("Already shared");ConsoleUI::pauseScreen();return;}
        if(shareCount>=200){ConsoleUI::printRed("Share capacity reached");ConsoleUI::pauseScreen();return;}
        string permStr = (permChoice == 2) ? "EDIT" : "VIEW";

        int newShareId = 501; for(int i=0;i<shareCount;i++) newShareId=max(newShareId,shares[i].shareId+1);
        shares[shareCount] = ShareRecord(newShareId, shareFileId, currentUser.getId(), recipientId, permStr);
        shareCount++;
        saveDataToFiles();

        ConsoleUI::printGreen("[SHARED] File shared with " + recipientName + " (" + permStr + " permission)!");
    } else if(opt==5){int id=-1;cout<<"File ID: ";if(!readNumber(id,[&](int n){for(int i=0;i<fileCount;i++) if(files[i].fileId==n && files[i].userId==currentUser.getId() && files[i].isDeleted==false) return true; return false;})) return;for(int i=0;i<fileCount;i++)if(files[i].fileId==id&&files[i].userId==currentUser.getId()&&!files[i].isDeleted){downloadFile(files[i]);return;}
    } else if (opt == 4) {
        int delId=-1;
        cout << "Enter File ID to delete: ";
        if(!readNumber(delId,[&](int n){for(int i=0;i<fileCount;i++) if(files[i].fileId==n && files[i].userId==currentUser.getId() && files[i].isDeleted==false) return true; return false;})) return;
        for (int i = 0; i < fileCount; i++) {
            if (files[i].fileId == delId && files[i].userId == currentUser.getId() && !files[i].isDeleted) {
                FileItem revised=files[i];revised.isDeleted=true;
                auto dest=filePath(revised);fs::create_directories(dest.parent_path());
                if(fs::exists(dest))throw runtime_error("Bin destination exists");
                auto previous=files[i];auto old=filePath(previous);fs::rename(old,dest);files[i]=revised;try{saveDataToFiles();}catch(...){files[i]=previous;fs::rename(dest,old);throw;}
                ConsoleUI::printYellow("[MOVED] File moved to Recycle Bin.");
            }
        }
    }
    ConsoleUI::pauseScreen();
}

// [5] Recycle Bin
void recycleBin(User& currentUser) {
    ConsoleUI::printSectionHeader("RECYCLE BIN");
    bool found = false;
    for (int i = 0; i < fileCount; i++) {
        if (files[i].userId == currentUser.getId() && files[i].isDeleted) {
            ConsoleUI::printRed("ID: " + numToStr(files[i].fileId) + " | " + files[i].fileName + " (" + numToStr((int)files[i].fileSizeMB) + " MB)");
            found = true;
        }
    }
    if (!found) {
        ConsoleUI::printGreen("Recycle Bin is empty.");
        ConsoleUI::pauseScreen();
        return;
    }

    cout << "\n[1] Restore File   [2] Delete Permanently   [0] Back\nChoice: ";
    int opt=0;
    if(!readMenu(opt,2) || opt==0) return;

    if (opt == 1 || opt == 2) {
        int targetId=-1;
        cout << "Enter File ID: ";
        if(!readNumber(targetId,[&](int n){for(int i=0;i<fileCount;i++) if(files[i].fileId==n && files[i].userId==currentUser.getId() && files[i].isDeleted==true) return true; return false;})) return;
        for (int i = 0; i < fileCount; i++) {
            if (files[i].fileId == targetId && files[i].userId == currentUser.getId() && files[i].isDeleted) {
                if (opt == 1) {
                    FileItem revised=files[i];revised.isDeleted=false;
                    auto dest=filePath(revised);if(fs::exists(dest))throw runtime_error("Restore destination exists");
                    auto previous=files[i];auto old=filePath(previous);fs::rename(old,dest);files[i]=revised;try{saveDataToFiles();}catch(...){files[i]=previous;fs::rename(dest,old);throw;}
                    ConsoleUI::printGreen("[RESTORED] File is back in My Files!");
                } else {
                    string confirm;cout<<"Type DELETE to permanently remove: ";if(!readText(confirm)||confirm!="DELETE")return;
                    auto doomed=payload(targetId);auto quarantine=doomed.parent_path()/".pending_delete";if(fs::exists(quarantine)){ConsoleUI::printRed("Pending deletion requires recovery");break;}fs::rename(doomed,quarantine);
                    for(int j=0;j<shareCount;)if(shares[j].fileId==targetId){shares[j]=shares[--shareCount];}else j++;
                    currentUser.freeStorage(files[i].fileSizeMB);
                    for (int j = i; j < fileCount - 1; j++) {
                        files[j] = files[j + 1];
                    }
                    fileCount--;
                    saveDataToFiles();
                    error_code ec;fs::remove(quarantine,ec);
                    ConsoleUI::printRed(ec?"Record removed; physical cleanup pending.":"[DELETED] Active vault file removed & storage freed.");
                }
                break;
            }
        }
    }
    ConsoleUI::pauseScreen();
}

// [7] Shared With Me (Branch 2 Feature)
void viewSharedWithMe(User& currentUser) {
    ConsoleUI::printSectionHeader("FILES SHARED WITH ME");
    bool found = false;

    for (int i = 0; i < shareCount; i++) {
        if (shares[i].sharedWithUserId == currentUser.getId()) {
            // Find file details
            for (int f = 0; f < fileCount; f++) {
                if (files[f].fileId == shares[i].fileId && !files[f].isDeleted) {
                    string ownerName = "Unknown";
                    for (int u = 0; u < userCount; u++) {
                        if (users[u].getId() == shares[i].ownerId) {
                            ownerName = users[u].getName();
                            break;
                        }
                    }
                    ConsoleUI::printCyan("File ID: " + numToStr(files[f].fileId) + " | " + files[f].fileName +
                                         " (" + numToStr((int)files[f].fileSizeMB) + " MB) | Owner: " + ownerName +
                                         " | Access: [" + shares[i].permission + "]");
                    found = true;
                }
            }
        }
    }

    if (!found) {
        ConsoleUI::printYellow("No files have been shared with you yet.");
        ConsoleUI::pauseScreen();
        return;
    }

    cout << "\n[1] Rename Shared File (Requires EDIT permission)   [2] Download   [0] Back\nChoice: ";
    int opt=0;
    if(!readMenu(opt,2) || opt==0) return;

    if(opt==2){int id=-1;cout<<"Shared file ID: ";if(!readNumber(id,[&](int n){for(int j=0;j<shareCount;j++) if(shares[j].fileId==n && shares[j].sharedWithUserId==currentUser.getId()) for(int i=0;i<fileCount;i++) if(files[i].fileId==n && !files[i].isDeleted) return true; return false;})) return;for(int j=0;j<shareCount;j++)if(shares[j].fileId==id&&shares[j].sharedWithUserId==currentUser.getId())for(int i=0;i<fileCount;i++)if(files[i].fileId==id&&!files[i].isDeleted){downloadFile(files[i]);return;}}
    if (opt == 1) {
        int targetFileId=-1;
        cout << "Enter Shared File ID: ";
        if(!readNumber(targetFileId,[&](int n){for(int j=0;j<shareCount;j++) if(shares[j].fileId==n && shares[j].sharedWithUserId==currentUser.getId() && shares[j].permission=="EDIT") for(int i=0;i<fileCount;i++) if(files[i].fileId==n && !files[i].isDeleted) return true; return false;})) return;

        bool allowed = false;
        for (int i = 0; i < shareCount; i++) {
            if (shares[i].sharedWithUserId == currentUser.getId() &&
                shares[i].fileId == targetFileId && shares[i].permission == "EDIT") {
                allowed = true;
                break;
            }
        }

        if (!allowed) {
            ConsoleUI::printRed("[ACCESS DENIED] You only have VIEW permission for this file!");
        } else {
            for (int f = 0; f < fileCount; f++) {
                if (files[f].fileId == targetFileId && !files[f].isDeleted) {
                    string newName;
                    cout << "Enter New Name for Shared File: ";
                    
                    if(!readText(newName)) return;
                    if(!fileNameOK(files[f].folderId,newName,files[f].fileId)){ConsoleUI::printRed("Invalid or duplicate file name");break;}
                    renameStored(files[f],newName);
                    ConsoleUI::printGreen("[SUCCESS] Shared file renamed to '" + newName + "'!");
                    break;
                }
            }
        }
    }
    ConsoleUI::pauseScreen();
}

// [8] Change Password (Branch 2 Feature)
void changeUserPassword(User& currentUser) {
    ConsoleUI::printSectionHeader("CHANGE ACCOUNT PASSWORD");
    string oldPass, newPass;

    cout << "Enter Current Password : ";
    if(!readText(oldPass)) return;

    if (!currentUser.checkPassword(oldPass)) {
        ConsoleUI::printRed("[ERROR] Current password is incorrect!");
        ConsoleUI::pauseScreen();
        return;
    }

    ConsoleUI::printYellow("\nNew Password Rules: 8+ chars, 1 Uppercase, 1 Lowercase, 1 Number");
    cout << "Enter New Password     : ";
    if(!readText(newPass)) return;

    if (!isValidPassword(newPass)) {
        ConsoleUI::printRed("[WEAK PASSWORD] Password does not meet security requirements!");
    } else {
        currentUser.setPassword(newPass);
        saveDataToFiles();
        ConsoleUI::printGreen("[SUCCESS] Password updated securely!");
    }
    ConsoleUI::pauseScreen();
}

// User Dashboard
void userDashboard(User& currentUser) {
    int choice = 0;
    while (true) {
        ConsoleUI::printLogoBanner();
        ConsoleUI::printSectionHeader("USER WORKSPACE: " + currentUser.getName());
        ConsoleUI::printCyan     ("  [1] Create Folder");
        ConsoleUI::printCyan     ("  [2] View & Rename My Folders");
        ConsoleUI::printGreen    ("  [3] Transfer File to Vault (Max 20 MB)");
        ConsoleUI::printGreen    ("  [4] My Files (Search / Rename / Share / Delete)");
        ConsoleUI::printYellow   ("  [5] Recycle Bin");
        ConsoleUI::printBoldWhite("  [6] Storage Summary (" + numToStr((int)currentUser.getUsedStorage()) + " MB used)");
        ConsoleUI::printCyan     ("  [7] Shared With Me");
        ConsoleUI::printYellow   ("  [8] Change Password");
        ConsoleUI::printGreen    ("  [9] Sync to Google Drive");
        ConsoleUI::printGreen("  [10] Create Text File");
        ConsoleUI::printRed      ("  [0] Logout");
        ConsoleUI::printCyan     ("\nprivix@user:~$ Enter choice: ", false);

        if (!readMenu(choice, 10)) return;

        switch (choice) {
            case 1: createFolder(currentUser); break;
            case 2: viewMyFolders(currentUser); break;
            case 3: uploadFile(currentUser); break;
            case 4: manageMyFiles(currentUser); break;
            case 5: recycleBin(currentUser); break;
            case 6:
                ConsoleUI::printSectionHeader("STORAGE SUMMARY");
                ConsoleUI::printGreen("Total Used Storage : " + numToStr((int)currentUser.getUsedStorage()) + " MB");
                ConsoleUI::printCyan ("Folder Quota Limit : 5120 MB (5 GB) per folder");
                ConsoleUI::pauseScreen();
                break;
            case 7: viewSharedWithMe(currentUser); break;
            case 8: changeUserPassword(currentUser); break;
            case 9: syncToGoogleDrive(currentUser.getName(), currentUser.getId()); break;
            case 10: uploadFile(currentUser,true); break;
            case 0:
                ConsoleUI::showLoadingBar("Logging out securely");
                return;
            default:
                ConsoleUI::printRed("[!] Invalid option!");
                ConsoleUI::pauseScreen();
        }
    }
}

// Admin Dashboard
void adminDashboard() {
    int choice = 0;
    while (true) {
        ConsoleUI::printLogoBanner();
        ConsoleUI::printSectionHeader("ADMIN CONTROL PANEL");
        ConsoleUI::printGreen ("  [1] Users (" + numToStr(userCount) + ")  [2] Unlock User  [3] Stats");
        ConsoleUI::printYellow("  [4] Audit Logs  [5] All Files    [6] Save to Google Drive  [7] Create Admin  [8] List Admins  [0] Logout");
        ConsoleUI::printCyan  ("\nprivix@admin:~$ Enter choice: ", false);

        if (!readMenu(choice, 8)) return;
        if (choice == 0) { ConsoleUI::showLoadingBar("Closing Admin session"); break; }
        else if (choice == 1) {
            for (int i = 0; i < userCount; i++)
                ConsoleUI::printGreen("ID: " + numToStr(users[i].getId()) + " | " + users[i].getName() + " | " + users[i].getEmail() + (users[i].getLocked() ? " [LOCKED]" : " [ACTIVE]"));
            ConsoleUI::pauseScreen();
        } else if (choice == 2) {
            int unlockId=-1; cout << "Enter User ID to unlock: "; if(!readNumber(unlockId,[&](int n){for(int i=0;i<userCount;i++)if(users[i].getId()==n)return true;return false;})) continue;
            for (int i = 0; i < userCount; i++) {
                if (users[i].getId() == unlockId) {
                    users[i].unlockAccount(); saveDataToFiles();
                    addLog("[ADMIN] Unlocked User ID " + numToStr(unlockId));
                    ConsoleUI::printGreen("[OK] User account unlocked!");
                }
            }
            ConsoleUI::pauseScreen();
        } else if (choice == 3) {
            ConsoleUI::printCyan("Users: " + numToStr(userCount) + " | Folders: " + numToStr(folderCount) + " | Files: " + numToStr(fileCount) + " | Shares: " + numToStr(shareCount));
            ConsoleUI::pauseScreen();
        } else if (choice == 4) {
            ifstream log(dbPath("logs.txt")); string line;
            if (!log) ConsoleUI::printYellow("No activity logs yet.");
            else while (getline(log, line)) ConsoleUI::printCyan(line);
            ConsoleUI::pauseScreen();
        } else if (choice == 5) {
            for (int i = 0; i < fileCount; i++)
                ConsoleUI::printGreen("File ID: " + numToStr(files[i].fileId) + " | User ID: " + numToStr(files[i].userId) + (files[i].isDeleted ? " [BIN]" : " [ACTIVE]"));
            ConsoleUI::pauseScreen();
        } else if (choice == 6) syncToGoogleDrive("Admin_FullSystem", 1);
        else if(choice==7){string n,e,p;cout<<"Admin name: ";if(!readText(n))continue;cout<<"Admin email: ";if(!readText(e))continue;cout<<"Admin password: ";if(!readText(p))continue;if(adminCount>=50||!validName(n)||!isValidEmail(e)||emailUsed(e)||!isValidPassword(p))ConsoleUI::printRed("Invalid or duplicate admin details");else{admins[adminCount]=Admin(adminCount+1,n,lower(e),newPassword(p));adminCount++;saveDataToFiles();addLog("[ADMIN] Created "+lower(e));ConsoleUI::printGreen("Admin created");}ConsoleUI::pauseScreen();}
        else if(choice==8){for(int i=0;i<adminCount;i++)ConsoleUI::printCyan(admins[i].getName()+" | "+admins[i].getEmail());ConsoleUI::pauseScreen();}
    }
}

void registerUser() {
    ConsoleUI::printLogoBanner();
    ConsoleUI::printSectionHeader("NEW USER REGISTRATION");
    string name, email, pass;

    cout << "Enter Full Name : ";
    
    if(!readText(name)) return;
    while(!validName(name)){ConsoleUI::printRed("Invalid name. Try again.");cout<<"Full name";if(!readText(name))return;}

    while (true) {
        if(cin.eof()) return;
        cout << "Enter Email (e.g. user@example.com) : ";
        if(!readText(email)) return;

        if (!isValidEmail(email)) {
            ConsoleUI::printRed("[INVALID EMAIL] Format must be like name@domain.com (no spaces). Try again!\n");
            continue;
        }

        bool alreadyExists = emailUsed(email);
        for (int i = 0; i < userCount; i++) {
            if (lower(users[i].getEmail()) == lower(email)) {
                alreadyExists = true;
                break;
            }
        }
        if (alreadyExists) {
            ConsoleUI::printRed("[ERROR] This email is already registered! Use another email.\n");
            continue;
        }
        break;
    }

    ConsoleUI::printYellow("\n--- PASSWORD REQUIREMENTS ---");
    ConsoleUI::printCyan  ("  * Minimum 8 characters long");
    ConsoleUI::printCyan  ("  * At least 1 Uppercase letter (A-Z)");
    ConsoleUI::printCyan  ("  * At least 1 Lowercase letter (a-z)");
    ConsoleUI::printCyan  ("  * At least 1 Number (0-9)");
    ConsoleUI::printYellow("-----------------------------\n");

    while (true) {
        if(cin.eof()) return;
        cout << "Create Password : ";
        if(!readText(pass)) return;

        if (!isValidPassword(pass)) {
            ConsoleUI::printRed("[WEAK PASSWORD] Must have 8+ chars, 1 Uppercase, 1 Lowercase & 1 Digit! Try again.\n");
        } else {
            ConsoleUI::printGreen("[OK] Strong password accepted!\n");
            break;
        }
    }

    ConsoleUI::printYellow("Demo verification only: no email is sent.");
    ConsoleUI::printYellow("[DEMO OTP CODE]: 482910");
    string otp;
    cout << "Enter OTP to verify account: ";
    if(!readText(otp)) return;
    for(int attempt=1;otp!="482910" && attempt<3;attempt++){ConsoleUI::printRed("Wrong OTP. Try again.");cout<<"OTP";if(!readText(otp))return;}

    if (otp == "482910") {
        if(userCount>=50||!validName(name)){ConsoleUI::printRed("Invalid name or user capacity reached");ConsoleUI::pauseScreen();return;}
        int newId = userCount + 101;
        users[userCount] = User(newId, name, lower(email), newPassword(pass), false, 0.0);
        fs::create_directories(safeVaultPath(userVault(newId)/"Recycle_Bin"));
        userCount++;
        saveDataToFiles();
        ConsoleUI::printGreen("\n[SUCCESS] Account verified & saved! Your User ID is: " + numToStr(newId));
    } else {
        ConsoleUI::printRed("\n[ERROR] Wrong OTP! Registration cancelled.");
    }
    ConsoleUI::pauseScreen();
}

void loginUser() {
    ConsoleUI::printLogoBanner();
    ConsoleUI::printSectionHeader("USER LOGIN TERMINAL");
    string email, pass;
    int index=-1;
    while(index<0){
        cout<<"Email"; if(!readText(email))return;
        if(!isValidEmail(email)){ConsoleUI::printRed("Invalid email format. Try again.");continue;}
        for(int i=0;i<userCount;i++)if(lower(users[i].getEmail())==lower(email)){index=i;break;}
        if(index<0)ConsoleUI::printRed("User not found. Try again or go back.");
    }
    User& user=users[index];
    while(!user.getLocked()){
        cout<<"Password";if(!readText(pass))return;
        if(user.checkPassword(pass)){
            if(user.getAttempts()!=0){user.resetAttempts();saveDataToFiles();}
            ConsoleUI::showLoadingBar("Authenticating credentials");userDashboard(user);return;
        }
        user.recordFailedAttempt();saveDataToFiles();
        if(!user.getLocked())ConsoleUI::printRed("Wrong password. Try again or go back.");
    }
    ConsoleUI::printRed("Account is LOCKED. Contact Admin.");ConsoleUI::pauseScreen();
}

void loginAdmin() {
    ConsoleUI::printLogoBanner();
    ConsoleUI::printSectionHeader("ADMIN ROOT LOGIN");
    string email, pass;
    cout << "Admin Email    : ";
    if(!readText(email)) return;
    cout << "Admin Password : ";
    if(!readText(pass)) return;

    for(int i=0;i<adminCount;i++) if (lower(admins[i].getEmail()) == lower(email) && admins[i].checkPassword(pass)) {
        ConsoleUI::showLoadingBar("Verifying Root Privileges");
        adminDashboard(); return;
    } {
        ConsoleUI::printRed("\n[ACCESS DENIED] Invalid Admin credentials!");
        ConsoleUI::pauseScreen();
    }
}

void showMainMenu() {
    int choice = 0;
    while (true) {
        ConsoleUI::printLogoBanner();
        ConsoleUI::printSectionHeader("PRIVIX MAIN ACCESS TERMINAL");
        ConsoleUI::printGreen    ("  [1] Admin Login");
        ConsoleUI::printCyan     ("  [2] User Login");
        ConsoleUI::printYellow   ("  [3] New User Registration");
        ConsoleUI::printBoldWhite("  [4] About PRIVIX");
        ConsoleUI::printRed      ("  [0] Exit System");
        ConsoleUI::printGreen    ("\n------------------------------------------------------------------");
        ConsoleUI::printCyan     ("privix@root:~$ Enter command choice: ", false);

        if (!readMenu(choice, 4)) return;

        switch (choice) {
            case 1: loginAdmin(); break;
            case 2: loginUser(); break;
            case 3: registerUser(); break;
            case 4: showAboutPrivix(); break;
            case 0:
                ConsoleUI::showLoadingBar("Terminating secure session");
                ConsoleUI::printGreen("[SYSTEM] Session closed safely. Goodbye!");
                return;
            default:
                ConsoleUI::printRed("\n[!] Invalid choice! Select between 0 and 4.");
                ConsoleUI::pauseScreen();
        }
    }
}

int main() {
    try { loadDataFromFiles();
    ConsoleUI::initConsole();
    ConsoleUI::printLogoBanner();
    ConsoleUI::showLoadingBar("Initializing PRIVIX Security Kernel");
    ConsoleUI::showLoadingBar("Loading Console Graphics Engine");
    showMainMenu();
    return 0;
    } catch(const InputCancelled&){cout<<"Connection cancelled safely.\n";return 0;} catch(const exception& e){cerr<<"[ERROR] "<<e.what()<<". Session stopped to prevent further writes.\n"; return 1;}
}
