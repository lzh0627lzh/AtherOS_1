#define _HAS_STD_BYTE 0
#include <windows.h>
#include "Big_char.h"
#include "Hash.h"
#include <algorithm>
#include <cctype>
#include <charconv>
#include <cmath>
#include <conio.h>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <nlohmann/json.hpp>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
namespace fs = std::filesystem;
using json = nlohmann::json;

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
std::random_device rd;
mt19937 rnd(rd());

struct SettingData {
    bool system_download;
    string AtherOS_version;
    int AtherOS_vnum;
    string Welcome_word;
    string Hash_1;
    string Hash_2;
    string Hash_3;
    string Hash_4;
} setting;

struct AppData {
    string name;
    string executable;
    string version;
    string author;
} app[20];

int app_num = 0;

namespace other {
vector<string> input();
bool is_valid_integer(const string &s);
int inint();
}; // namespace other
using namespace other;

//!====================================================================

namespace jsonaa {
void init_setting(json &j) {
    string path = "..\\AtherOS_File\\setting.json";
    ifstream fin(path);
    j["system_download"] = false;
    j["AtherOS_version"] = "1.1.2(2701.1120)";
    j["AtherOS_vnum"] = 1011;
    j["Welcome_word"] = "欢迎!";
    j["Hash_1"] = Hash1("123456");
    j["Hash_2"] = Hash2("123456");
    j["Hash_3"] = Hash3("123456");
    j["Hash_4"] = Hash4("123456");
    ofstream fout(path);
    fout << j.dump(4);
    fout.close();
}
void InputSetting() {
    string path = "..\\AtherOS_File\\setting.json";
    fs::create_directories("..\\AtherOS_File");
    ifstream fin(path);
    json j;
    if (!fin.is_open()) {
        init_setting(j);
        fin.open(path);
    }
    try {
        fin >> j;
    } catch (const json::parse_error &e) {
        init_setting(j);
    }
    fin.close();
    setting.system_download = j.value<bool>("system_download", true);
    setting.AtherOS_version = j.value<string>("AtherOS_version", "1.1.2(2701.1120)");
    setting.AtherOS_vnum = j.value<int>("AtherOS_vnum", 1100);
    setting.Welcome_word = j.value<string>("Welcome_word", "欢迎!");
    setting.Hash_1 = j.value<string>("Hash_1", Hash1("123456"));
    setting.Hash_2 = j.value<string>("Hash_2", Hash2("123456"));
    setting.Hash_3 = j.value<string>("Hash_3", Hash3("123456"));
    setting.Hash_4 = j.value<string>("Hash_4", Hash4("123456"));
    return;
}

json LoadSetting() {
    string path = "..\\AtherOS_File\\setting.json";
    fs::create_directories("..\\AtherOS_File");
    ifstream fin(path);
    json j;
    if (!fin.is_open()) {
        init_setting(j);
        fin.open(path);
    }
    try {
        fin >> j;
    } catch (const json::parse_error &e) {
        init_setting(j);
    }
    fin.close();
    return j;
}

void input_appjson() {
    fs::path root = R"(..\..\app)";
    try {
        for (const auto &entry : fs::recursive_directory_iterator(root)) {
            if (entry.is_regular_file() && entry.path().filename() == "app.json") {
                std::ifstream fin(entry.path());
                if (fin.is_open()) {
                    json j;
                    try {
                        fin >> j;
                    } catch (const json::parse_error &e) {
                        continue;
                    }
                    app_num++;
                    app[app_num].name = j["name"].get<std::string>();
                    app[app_num].executable = j["executable"].get<std::string>();
                    app[app_num].version = j["version"].get<std::string>();
                    app[app_num].author = j["author"].get<std::string>();
                    fin.close();
                }
            }
        }
    } catch (const fs::filesystem_error &e) {
        std::cerr << "Error: " << e.what() << '\n';
    }
}

void init_log(json &j) {
    j = json::array();
}

void Log(const string &logn) {
    string path = R"(..\AtherOS_File\Ather_log.json)";
    fs::create_directories(R"(..\AtherOS_File)");
    json j;
    ifstream fin(path);
    if (fin.is_open()) {
        try {
            fin >> j;
            if (!j.is_array())
                init_log(j);
        } catch (const json::parse_error &) {
            init_log(j);
        }
        fin.close();
    } else {
        init_log(j);
    }
    time_t t = time(nullptr);
    tm lt{};
    localtime_s(&lt, &t);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y/%m/%d %H:%M:%S", &lt);
    json item;
    item["time"] = string(buf);
    item["msg"] = logn;
    j.push_back(item);
    ofstream fout(path);
    if (fout.is_open()) {
        fout << j.dump(4);
        fout.close();
    }
    return;
}

} // namespace jsonaa
using namespace jsonaa;

//!====================================================================

namespace windowsapi {
void RestartSelf() {
    wchar_t buf[MAX_PATH];
    GetModuleFileNameW(NULL, buf, MAX_PATH);
    ShellExecuteW(NULL, L"open", buf, NULL, NULL, SW_SHOWNORMAL);
    ExitProcess(0);
}

bool RunNoWindow(const char *exe) {
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    BOOL ok = CreateProcessA(
        exe,
        nullptr,
        nullptr,
        nullptr,
        FALSE,
        CREATE_NO_WINDOW,
        nullptr,
        nullptr,
        &si,
        &pi);
    if (!ok)
        return false;
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return true;
}

void SetCursorVisible(bool show) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO ci;
    GetConsoleCursorInfo(hOut, &ci);
    ci.bVisible = show;
    SetConsoleCursorInfo(hOut, &ci);
}
} // namespace windowsapi
using namespace windowsapi;

//!====================================================================

namespace system_op {
bool system_download() {
    json j = LoadSetting();
    return j.value<bool>("system_download", false);
}

string InputPass() {
    string pwd;
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD ir;
    DWORD readCnt;
    while (true) {
        ReadConsoleInput(hIn, &ir, 1, &readCnt);
        if (ir.EventType != KEY_EVENT || !ir.Event.KeyEvent.bKeyDown)
            continue;
        WCHAR ch = ir.Event.KeyEvent.uChar.UnicodeChar;
        if (ch == L'\r') {
            break;
        }
        if (ch == L'\b') {
            if (!pwd.empty()) {
                pwd.pop_back();
                cout << "\b \b";
                cout.flush();
            }
            continue;
        }
        if (ch >= 32 && ch <= 126) {
            pwd += (char)ch;
            cout << '.';
            cout.flush();
        }
    }
    cout << '\n';
    return pwd;
}

void download_s() {
    wchar_t buf[MAX_PATH];
    GetModuleFileNameW(NULL, buf, MAX_PATH);
    fs::path exepath(buf);
    fs::path target = exepath.parent_path() / ".." / ".." / "system" / "AtherOS_Other" / "download_AtherOS.exe";
    string cmd = "\"" + target.string() + "\"";
    system(cmd.c_str());
    Sleep(rnd() % 1700 + 500);
    system("cls");
    return;
}

void Boot() {
    Log("boot: enter boot sequence");
    Sleep(500);
    cout << "正在加载AtherOS_1: ";
    cout.flush();
    Sleep(500);
    for (int i = 0; i <= 100; i++) {
        cout << '\r' << "正在加载AtherOS_1: " << i << "%";
        cout.flush();
        if (rnd() % 15 + 1 != 1) {
            Sleep(rnd() % 30 + 10);
        } else {
            Sleep(rnd() % 300 + 100);
        }
        if (i == 0) {
            Sleep(rnd() % 700 + 300);
        }
    }
    cout.flush();
    cout << '\n';
    cout << "加载成功! 正在进入系统" << '\n';
    print_big("ATHEROS_1");
    cout.flush();
    cout << '\n';
    Sleep(rnd() % 1500 + 500);
    system("cls");
    cout.flush();
    system("cls");
    cout.flush();
    Log("boot: boot completed");
    while (true) {
        cout << "请输入密码(默认密码为123456): ";
        cout.flush();
        string pwd = InputPass();
        cout.flush();
        cout << "请稍后, 正在验证密码";
        cout.flush();
        cout << '\n';
        cout.flush();
        if (Hash1(pwd) == setting.Hash_1 && Hash2(pwd) == setting.Hash_2 && Hash3(pwd) == setting.Hash_3 && Hash4(pwd) == setting.Hash_4) {
            Log("auth: password verify passed");
            cout << "密码正确!";
            Sleep(1000);
            break;
        } else {
            Log("auth: password verify rejected");
            cout << "密码错误, 请重新输入";
            cout << "\n";
            continue;
        }
    }
    string Welcome_word = setting.Welcome_word;
    cout << Welcome_word << '\n';
    Sleep(rnd() % 1500 + 1200);
    system("cls");
    cout.flush();
    return;
}

void Time() {
    time_t t = time(NULL);
    tm lt{};
    localtime_s(&lt, &t);
    cout << setw(4) << setfill('0') << lt.tm_year + 1900 << "/"
         << setw(2) << setfill('0') << lt.tm_mon + 1 << "/"
         << setw(2) << setfill('0') << lt.tm_mday << " "
         << setw(2) << setfill('0') << lt.tm_hour << ":"
         << setw(2) << setfill('0') << lt.tm_min << ":"
         << setw(2) << setfill('0') << lt.tm_sec << '\n';
    cout.flush();
    return;
}

void About() {
    cout.flush();
    cout << "系统版本: " << setting.AtherOS_version << '\n';
    cout << "系统平台: " << "LZH_Ather1.0" << '\n';
    cout << "运行环境: " << "WindowsXP(x64)及以上, 推荐Windows10(x64)/11" << '\n';
}

void Change_Password() {
    bool old = false;
    for (int i = 1; i <= 3; i++) {
        cout << "请输入旧密码(默认密码为123456): ";
        cout.flush();
        string old_pwd = InputPass();
        cout << "请稍后, 正在验证密码";
        cout.flush();
        cout << '\n';
        cout.flush();
        if (Hash1(old_pwd) == setting.Hash_1 && Hash2(old_pwd) == setting.Hash_2 && Hash3(old_pwd) == setting.Hash_3 && Hash4(old_pwd) == setting.Hash_4) {
            cout << "密码正确!";
            old = true;
            Sleep(1100);
            break;
        } else {
            cout << "密码错误, 请重新输入";
            cout << "\n";
            continue;
        }
    }
    if (old) {
        for (int i = 1; i <= 3; i++) {
            cout << "请输入新密码: ";
            cout.flush();
            string new_pwd = InputPass();
            cout << '\n';
            cout << "请再次输入新密码: ";
            cout.flush();
            string pwd = InputPass();
            if (new_pwd != pwd) {
                cout << "两次输入的密码不一致, 请重新输入" << '\n';
                continue;
            } else {
                Log("auth: password updated");
                cout << "请稍后";
                cout << '\n';
                json j = LoadSetting();
                j["Hash_1"] = Hash1(pwd);
                j["Hash_2"] = Hash2(pwd);
                j["Hash_3"] = Hash3(pwd);
                j["Hash_4"] = Hash4(pwd);
                string path = "..\\AtherOS_File\\setting.json";
                fs::create_directories("..\\AtherOS_File");
                ofstream fout(path);
                fout << j.dump(4);
                fout.close();
                cout << "设置完成!";
                cout << '\n';
                InputSetting();
                return;
            }
        }
        cout << "设置失败! ";
        cout << '\n';
        return;
    } else {
        cout << "旧密码验证失败!";
        cout << '\n';
        return;
    }
}

void Help() {
    cout << "===============help===============" << '\n';
    cout << "0. exit            退出系统" << '\n';
    cout << "1. time            查看本地时间" << '\n';
    cout << "2. about           查看系统信息" << '\n';
    cout << "3. change password 更改密码" << '\n';
    cout << "4. clean           清空屏幕" << '\n';
    cout << "5. log             日志功能" << '\n';
    cout << "6. app             进入应用列表" << '\n';
    cout << "7. help            查看帮助" << '\n';
    return;
}

void Clean() {
    system("cls");
    cout.flush();
    return;
}

void Ather_Exit() {
    cout << "系统即将退出";
    cout.flush();
    Sleep(1000);
    exit(1);
    return;
}

void ShowLog() {
    string path = R"(..\AtherOS_File\Ather_log.json)";
    ifstream fin(path);
    if (!fin.is_open()) {
        cout << "Log file not found.\n";
        return;
    }
    json j;
    try {
        fin >> j;
    } catch (...) {
        cout << "Log parse error.\n";
        return;
    }
    if (!j.is_array())
        return;
    cout << "================AtherOS Log================\n";
    for (auto &entry : j) {
        cout << '[' << entry["time"].get<string>() << "] " << entry["msg"].get<string>() << '\n';
    }
}
/// @brief 
void App() {
    cout << "=================App Centre=================" << '\n';
    cout << "0. exit         退出应用中心" << '\n';
    cout.flush();
    for (int i = 1; i <= app_num; i++) {
        cout << i << ". " << app[i].name << '\n';
    }
    while (true) {
        cout << "App> ";
        cout.flush();
        int op;
        op = inint();
        if (op == 0) {
            system("cls");
            return;
        } else if (op >= 1 && op <= app_num) {
            cout << "0.退出" << '\n';
            cout << "1.打开应用" << '\n';
            cout << "2.应用详情" << '\n';
            cout << "> ";
            cout.flush();
            int x;
            x = inint();
            if (x == 0) {
                continue;
            } else if (x == 1) {
                std::string start = "start \"" + app[op].executable + "\"";
                string l = "app: start " + app[op].name;
                Log(l);
                system(start.c_str());
            } else if (x == 2) {
                cout << "1.应用名称: " << app[op].name << '\n';
                cout << "2.应用版本: " << app[op].version << '\n';
                cout << "3.应用作者: " << app[op].author << '\n';
                continue;
            }
        } else {
            cout << "无效编号\n";
        }
        cout.flush();
    }
    return;
}

void ather(vector<string> tokens, string perm) {
    int num = tokens.size();
    if (perm != "user" && perm != "system" && perm != "sudo") {
        Log("safe: deny unauthorized requests");
        return;
    }
    if (num == 0)
        return;
    if (num == 1 && tokens[0] == "time") {
        Log("shell: execute time");
        Time();
    } else if (num == 1 && tokens[0] == "about") {
        Log("shell: execute about");
        About();
    } else if (num == 2 && tokens[0] == "change" && tokens[1] == "password") {
        Log("shell: execute change password");
        Change_Password();
    } else if (num == 1 && tokens[0] == "help") {
        Log("shell: execute help");
        Help();
    } else if (num == 1 && tokens[0] == "clean") {
        Log("shell: execute clean");
        Clean();
    } else if (num == 1 && tokens[0] == "exit") {
        Log("shell: execute exit");
        Ather_Exit();
    } else if (num == 1 && tokens[0] == "app") {
        Log("shell: execute app");
        App();
    } else if (num == 1 && tokens[0] == "log") {
        Log("shell: excute log");
        while (true) {
            int op1;
            cout << "0.退出 " << "1.打印日志 " << "2.清空日志 ";
            cout.flush();
            cin >> op1;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (op1 == 0) {
                break;
            } else if (op1 == 1) {
                ShowLog();
            } else if (op1 == 2) {
                int op2;
                json j;
                cout << "确定清空日志吗?\n1. 确定  2. 不了";
                cout.flush();
                cin >> op2;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (op2 == 1) {
                    string path = R"(..\AtherOS_File\Ather_log.json)";
                    init_log(j);
                    ofstream fout(path);
                    if (fout.is_open()) {
                        fout << j.dump(4);
                        fout.close();
                    }
                }
                cout.flush();
            }
        }
        cout.flush();
    } else {
        cout << "未知指令，请重新输入" << '\n';
        cout.flush();
    }
    cout.flush();
}

void ShellLoop() {
    while (true) {
        cout << "AtherOS> ";
        cout.flush();
        vector<string> tokens = other::input();
        ather(tokens, "user");
    }
}

} // namespace system_op
using namespace system_op;

//!===================================================================

namespace other {
vector<string> input() {
    vector<string> args;
    string line;
    getline(cin, line);
    string cur;
    for (int i = 0; i < line.size(); ++i) {
        if (line[i] == ' ') {
            args.push_back(cur);
            cur.clear();
        } else {
            cur += line[i];
        }
    }
    if (!cur.empty())
        args.push_back(cur);
    return args;
}
bool is_valid_integer(const string &s) {
    if (s.empty())
        return false;
    int i = 0;
    if (s[0] == '+' || s[0] == '-') {
        if (s.size() == 1)
            return false;
        i = 1;
    }
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9')
            return false;
    }
    return true;
}
int inint() {
    while (true) {
        vector<string> line = input();
        if (line.empty())
            continue;
        if (line.size() != 1) {
            cout << "输入违法，请重新输入\n>";
            continue;
        }
        string s = line[0];
        if (!is_valid_integer(s)) {
            cout << "不是合法整数，请重新输入\n>";
            continue;
        }
        char *endptr;
        long long tmp = strtoll(s.c_str(), &endptr, 10);
        if (*endptr != '\0') {
            cout << "数字转换失败，请重新输入\n>";
            continue;
        }
        if (tmp < -2147483648LL || tmp > 2147483647LL) {
            cout << "整数超出 int 范围，请重新输入\n>";
            continue;
        }
        return (int)tmp;
    }
}
} // namespace other
using namespace other;

//!===================================================================

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    LoadSetting();
    InputSetting();
    input_appjson();
    if (!system_download()) {
        download_s();
    }
    cout.flush();
    Boot();
    cout.flush();
    system("cls");
    cout << "========================AtherOS_1========================";
    cout << '\n';
    cout.flush();
    RunNoWindow("Ather_Security.exe");
    ShellLoop();
    return 0;
}
