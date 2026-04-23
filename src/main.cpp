#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
#include <cctype>
#include <windows.h>
#include <iomanip>
#include <map>
#include <sstream>
#include <locale>
#include <conio.h>
#include <limits>

using namespace std;

//  ASCII码加密解密函数 
string encrypt_text(const string& text) {
    string encrypted = "";
    for (char c : text) {
        encrypted += char(c - 5);  // 每个字符的ASCII码减5
    }
    return encrypted;
}

string decrypt_text(const string& text) {
    string decrypted = "";
    for (char c : text) {
        decrypted += char(c + 5);  // 每个字符的ASCII码加5
    }
    return decrypted;
}

// 简单的控制台颜色 
class ConsoleColor {
private:
    HANDLE hConsole;
public:
    ConsoleColor() {
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    }

    void setColor(WORD color) {
        SetConsoleTextAttribute(hConsole, color);
    }

    void reset() {
        SetConsoleTextAttribute(hConsole, 7);
    }

    void printRed(const string& text) {
        setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        cout << text;
        reset();
    }

    void printGreen(const string& text) {
        setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << text;
        reset();
    }

    void printYellow(const string& text) {
        setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << text;
        reset();
    }

    void printBlue(const string& text) {
        setColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        cout << text;
        reset();
    }

    void printCyan(const string& text) {
        setColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        cout << text;
        reset();
    }

    void printMagenta(const string& text) {
        setColor(FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        cout << text;
        reset();
    }
};

ConsoleColor cc;

// 简单的字符
#define CHECK_MARK "√"
#define CROSS_MARK "×"
#define WARNING_MARK "!"
#define INFO_MARK "i"
struct Admin {
    string a_username;
    string a_password;
};
struct StudentRecord {
    string username;
    string testTime;
    string chapter;
    int totalQuestions;
    int correctAnswers;
    double accuracy;
    vector<string> wrongQuestions;
};
vector<Admin> admins;
const string ADMIN_FILE = "admins.txt";
struct TestRecord {
    string username;           // 用户名
    string testTime;           // 测试时间
    string chapter;            // 章节
    int totalQuestions;        // 总题数
    int correctAnswers;        // 答对题数.

    double accuracy;           // 正确率
    vector<string> wrongQuestions;  // 错题ID列表
    vector<string> userAnswers;     // 用户答案列表
    vector<string> correctAnswersList; // 正确答案列表
};
struct WrongQuestionItem {
    string questionId;         // 题目ID
    string questionContent;    // 题目内容
    string userAnswer;         // 用户错误答案
    string correctAnswer;      // 正确答案
    string testTime;           // 错题时间
};
// 结构体定义
struct Question {
    string id;
    string content;
    string optionA;
    string optionB;
    string optionC;
    string optionD;
    string answer;
    int difficulty;
    int importance;
    int wrongCount;
};

struct Student {
    string username;
    string password;
    map<string, int> wrongQuestions;
    map<string, int> wrongCount;
    map<string, time_t> lastSeen;
};
vector<Student> students;
string currentUser = "";  // 当前登录用户（游客为空）
// 函数声明
vector<Question> readQuestionsFromFile(const string& filename);
void shuffleQuestions(vector<Question>& questions);
void startQuiz(vector<Question>& questions, Student* student = nullptr);
vector<Question> questionChoice(Student* student = nullptr);
void show_welcome_screen();
void show_main_menu();
void student_login();
void student_register();
bool validate_username(const string& username);
bool validate_password(const string& password);
void save_students(const vector<Student>& students);
vector<Student> load_students();
bool check_student_exists(const vector<Student>& students, const string& username);
void add_student(vector<Student>& students, const string& username, const string& password);
void save_student_data(Student& student);
void load_student_data(Student& student);

// 界面函数
void print_header(const string& title);
void print_centered(const string& text, int width = 60);
void print_line(char ch, int length);
void print_menu_item(int num, const string& text);
void print_success(const string& text);
void print_error(const string& text);
void print_warning(const string& text);
void print_info(const string& text);
void student_menu(const string& username, Student* student);
void view_test_records(const string& username);
void view_wrong_questions(const string& username);
void save_test_record(const TestRecord& record);
void update_wrong_questions(const string& username, const vector<string>& wrongQuestionIds,
    const vector<Question>& allQuestions, const vector<string>& userAnswers,
    const vector<string>& correctAnswers, const string& testTime);
vector<WrongQuestionItem> load_wrong_questions(const string& username);
void save_wrong_questions(const string& username, const vector<WrongQuestionItem>& wrongQuestions);
string getCurrentTime();
vector<Question> recommendQuestions(vector<Question>& allQuestions, Student& student, int count = 10);
double calculateQuestionScore(const Question& q, Student& student);
// 管理员登录注册
void admin_login();
void admin_register();
bool validate_a_username(const string& a_username);
bool validate_a_password(const string& a_password);
void save_admins(const vector<Admin>& admins);
vector<Admin> load_admins();
bool check_admin_exists(const vector<Admin>& admins, const string& a_username);
void add_admin(vector<Admin>& admins, const string& a_username, const string& a_password);

// 管理员菜单函数
void admin_menu(const string& username);
void menuKey();
void menuKey_Base();
void menuKey_Score();
void menuKey_Bank();
void display_student_info();
void manage_basic_info();
void manage_student_scores();
void manage_question_bank();

// 管理员子功能函数
void insert_student_info();
void delete_student_info();
void modify_student_info();

void view_questions();
void insert_question();
bool saveQuestionsToFile(const string& filename, const vector<Question>& questions);
void batch_insert_questions();
void delete_question();
void delete_question_by_id(vector<Question>& questions, const string& filename);
void delete_question_by_index(vector<Question>& questions, const string& filename);
void batch_delete_questions(vector<Question>& questions, const string& filename);
void search_and_delete_questions(vector<Question>& questions, const string& filename);
void modify_question();
void modify_question_by_id(vector<Question>& questions, const string& filename);
void modify_question_by_index(vector<Question>& questions, const string& filename);
void modify_single_question(Question& question, const string& filename, vector<Question>& questions);
// 全局变量
// 添加在学生成绩管理函数声明处
void view_all_student_scores();
void search_student_scores();
void analyze_student_scores();
void export_student_scores();
vector<StudentRecord> load_student_records(const string& username);
bool validate_a_username(const string& a_username);
bool validate_a_password(const string& a_password);
const string STUDENT_FILE = "students.txt";

// =================== 动态密码验证模块 ===================
const string PASSWORD_FILE = "dynamic_code.txt";

// 生成并保存动态密码
void generate_dynamic_password() {
    string time_str = getCurrentTime();
    string digits = "";

    // 提取时间中的数字
    for (char c : time_str) {
        if (isdigit(c)) digits += c;
    }

    // 数字加1234567
    long long code = stoll(digits) + 1234567;
    string password = to_string(code);

    // 保存到文件（覆盖模式）
    ofstream file(PASSWORD_FILE, ios::trunc);
    file << password;
    file.close();
}

// 验证密码
bool verify_dynamic_password() {
    // 读取保存的密码
    ifstream file(PASSWORD_FILE);
    string correct_password;
    file >> correct_password;
    file.close();

    cout << "请输入动态密码: ";
    string user_input;
    getline(cin, user_input);

    return (user_input == correct_password);
}

// 主验证函数
bool dynamic_password_auth() {
    generate_dynamic_password();  // 生成新密码


    int attempts = 3;
    while (attempts > 0) {
        if (verify_dynamic_password()) {
            cout << "✓ 验证成功！" << endl;
            return true;
        }
        else {
            attempts--;
            if (attempts > 0) {
                cout << "✗ 密码错误，还剩 " << attempts << " 次尝试" << endl;
            }
        }
    }

    cout << "✗ 验证失败，程序退出" << endl;
    return false;
}

// ==================== 终极分块进度条（每题一块，红绿分明）===================
string input_password_enhanced(const string& prompt) {
    string password = "";
    char ch;

    cout << prompt;

    while (true) {
        ch = _getch();

        if (ch == 13 || ch == 10) {  // 回车
            cout << endl;
            break;
        }
        else if (ch == 8 || ch == 127) {  // 退格
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        }
        else if (ch == 3) {  // Ctrl+C
            cout << "\n\n输入被中断" << endl;
            password = "";
            break;
        }
        else if (ch >= 32 && ch <= 126) {  // 所有可打印字符
            password.push_back(ch);
            cout << '*';
        }
    }

    return password;
}

void showProgress(int current, int total, const vector<bool>& results) {
    const int blockWidth = 3;
    int totalWidth = total * blockWidth;
    if (totalWidth > 78) totalWidth = 78;  // 防止太长

    cout << "\r";  // 回到行首

    // 第一行：文字信息
    cc.setColor(14);
    cout << "第 " << setw(2) << current << "/" << total << " 题    进度：";

    // 第二行：分块进度条
    cout << "\n     ";  // 缩进对齐
    for (int i = 0; i < total; ++i) {
        if (i < (int)results.size()) {
            // 已经答过的题
            if (results[i]) {
                cc.setColor(10);  // 绿色
                cout << "正确";
            }
            else {
                cc.setColor(12);  // 红色
                cout << "错误";
            }
        }
        else if (i == current - 1) {
            cc.setColor(15);  // 亮白：当前题
            cout << "正在";
        }
        else {
            cc.setColor(8);  // 灰色：未做
            cout << "待做";
        }
        if (i < total - 1) cout << " ";
    }

    // 第三行：图形块（纯视觉冲击力）
    cout << "\n     ";
    for (int i = 0; i < total; ++i) {
        if (i < current - 1) {
            if (results[i]) {
                cc.setColor(10);  // 绿色
                cout << "███";
            }
            else {
                cc.setColor(12);  // 红色
                cout << "▓▓▓";
            }
        }
        else if (i == current - 1) {
            cc.setColor(15);  // 亮白：当前题
            cout << "▶▶▶";
        }
        else {
            cc.setColor(8);  // 灰色：未做
            cout << "░░░";
        }
    }

    // 正确率
    int correctSoFar = 0;
    for (bool r : results) if (r) correctSoFar++;  // 统计已正确的题目数量

    double rate = (current == 0) ? 0 : (double)correctSoFar / current * 100;
    cc.setColor(14);
    cout << "    正确率：";
    if (rate >= 90) cc.setColor(10);
    else if (rate >= 70) cc.setColor(14);
    else if (rate >= 60) cc.setColor(6);
    else cc.setColor(12);
    cout << fixed << setprecision(1) << rate << "%";

    cc.setColor(7);
    cout << flush;
}

bool smartCompare(const Question& a, const Question& b) {
    if (currentUser.empty()) {
        // 游客模式：随机排序或按难度排序
        return false;  // 让sort保持原顺序或随机
    }

    Student* user = nullptr;
    for (auto& s : students) {
        if (s.username == currentUser) {
            user = &s;
            break;
        }
    }

    if (!user) {
        // 未找到用户，按难度排序
        return a.difficulty > b.difficulty;
    }

    // 计算每道题的优先级分数
    int scoreA = 0, scoreB = 0;

    // 错题越多越优先（从wrongQuestions读取）
    auto itA = user->wrongQuestions.find(a.id);
    auto itB = user->wrongQuestions.find(b.id);
    if (itA != user->wrongQuestions.end()) {
        scoreA += itA->second * 50;
    }
    if (itB != user->wrongQuestions.end()) {
        scoreB += itB->second * 50;
    }

    // 难度和重要性
    scoreA += a.difficulty * 10 + a.importance * 5;
    scoreB += b.difficulty * 10 + b.importance * 5;

    // 时间因素
    time_t now = time(0);
    auto lastA = user->lastSeen.find(a.id);
    auto lastB = user->lastSeen.find(b.id);

    if (lastA != user->lastSeen.end()) {
        scoreA += (now - lastA->second) / 86400;
    }
    if (lastB != user->lastSeen.end()) {
        scoreB += (now - lastB->second) / 86400;
    }

    return scoreA > scoreB;
}
void applySmartOrder(vector<Question>& questions) {
    if (!currentUser.empty()) {
        sort(questions.begin(), questions.end(), smartCompare);
        cout << "智能推荐已开启：你的错题和高频遗忘题会优先出现！" << endl;
    }
    else {
        // 游客随机
        random_device rd;
        mt19937 g(rd());
        shuffle(questions.begin(), questions.end(), g);
        cout << "游客模式：题目已随机打乱" << endl;
    }
}

// 学生数据管理函数
void save_students(const vector<Student>& students) {
    ofstream file(STUDENT_FILE);

    if (!file) {
        cerr << "无法保存学生数据！" << endl;
        return;
    }

    for (const auto& student : students) {
        string encrypted_username = encrypt_text(student.username);
        string encrypted_password = encrypt_text(student.password);
        file << encrypted_username << " " << encrypted_password << endl;
    }

    file.close();
}

vector<Student> load_students() {
    vector<Student> loaded_students;
    ifstream file(STUDENT_FILE);

    if (!file) {
        Student admin;
        admin.username = " ";
        admin.password = " ";
        loaded_students.push_back(admin);
        save_students(loaded_students);
        return loaded_students;
    }

    string encrypted_username, encrypted_password;
    while (file >> encrypted_username >> encrypted_password) {
        Student student;
        student.username = decrypt_text(encrypted_username);
        student.password = decrypt_text(encrypted_password);
        loaded_students.push_back(student);
    }

    file.close();
    return loaded_students;
}

bool check_student_exists(const vector<Student>& students, const string& username) {
    for (const auto& student : students) {
        if (student.username == username) {
            return true;
        }
    }
    return false;
}

void add_student(vector<Student>& students, const string& username, const string& password) {
    Student new_student;
    new_student.username = username;
    new_student.password = password;
    students.push_back(new_student);
}

//  主函数 
int main() {
    //使用系统默认编码（GBK），避免复杂编码问题
    system("chcp 936 > nul");
    system("cls");

    //    // 解决中文乱码问题
    //SetConsoleOutputCP(CP_UTF8);
    //SetConsoleCP(CP_UTF8);
    // 显示欢迎界面
    show_welcome_screen();

    // 加载学生数据
    students = load_students();
    admins = load_admins();
    // 显示主菜单
    show_main_menu();

    return 0;
}

//  界面函数实现 
void print_header(const string& title) {
    system("cls");
    print_line('=', 60);
    print_centered(title);
    print_line('=', 60);
    cout << endl;
}

void print_centered(const string& text, int width) {
    int padding = (width - static_cast<int>(text.length())) / 2;
    if (padding > 0) {
        cout << string(padding + 30, ' ');
    }
    cc.setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << text;
    cc.reset();
    cout << endl;
}

void print_line(char ch, int length) {
    cout << string(30, ' ') << string(length, ch) << endl;
}

void print_menu_item(int num, const string& text) {
    cc.printCyan("                                                    " + to_string(num) + ". ");
    cout << text << endl;
}

void print_success(const string& text) {
    cc.printGreen(CHECK_MARK " ");
    cout << text << endl;
}

void print_error(const string& text) {
    cc.printRed(CROSS_MARK " ");
    cout << text << endl;
}

void print_warning(const string& text) {
    cc.printYellow(WARNING_MARK " ");
    cout << text << endl;
}

void print_info(const string& text) {
    cc.printCyan(INFO_MARK " ");
    cout << text << endl;
}

//  欢迎界面 
void show_welcome_screen() {
    print_header("                                                    C语言学习自测系统");

    cout << endl;
    print_centered("                                                  版本 2.0 - 智能推题版");
    cout << endl;

    cc.printYellow("                                                欢迎使用C语言学习自测系统");
    cout << endl;
    cc.printYellow("                                          本系统采用智能算法为您推荐最适合的题目");
    cout << endl;
    cc.printYellow("                                                让学习更高效，让进步更明显");
    cout << endl;

    cout << endl;
    print_line('-', 60);
    cout << endl;

    cc.printBlue("                                          功能特色：");
    cout << endl;
    cout << "                                            * 智能推题：根据您的掌握情况推荐题目" << endl;
    cout << "                                            * 错题强化：重点练习易错题目" << endl;
    cout << "                                            * 个性化学习：针对薄弱环节专项训练" << endl;

    cout << endl;
    cout << "按回车键继续..." << endl;
    cin.get();
}


//  主菜单 
void show_main_menu() {
    int choice;

    do {
        print_header("                                                      主菜单");

        cout << "                                                    请选择操作：" << endl;
        cout << endl;
        print_menu_item(1, "学生登录");
        print_menu_item(2, "学生注册");
        print_menu_item(3, "管理员登录");
        print_menu_item(4, "游客体验（直接答题）");
        print_menu_item(0, "退出系统");
        cout << endl;
        print_line('-', 60);
        cout << endl;

        cout << "                                                    请输入选择 (0-4): ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            student_login();
            break;
        case 2:
            student_register();
            break;
        case 3:
            admin_login();
            break;
        case 10086:
            admin_register();  // 调用管理员注册函数
            break;
        case 4: {
            print_header("游客模式");
            cout << "您将以游客身份答题，答题记录不会被保存。" << endl << endl;
            cout << "按任意键开始答题...";
            cin.get();

            vector<Question> questions = questionChoice();
            if (!questions.empty()) {
                startQuiz(questions);
            }
            break;
        }
        case 0:
            print_header("退出系统");
            print_success("感谢使用C语言学习自测系统，再见！");
            return;
        default:
            print_error("无效选择，请重新输入！");
            cout << "按任意键继续...";
            cin.get();
            break;
        }
    } while (true);
}


//  学生菜单 
void student_menu(const string& username, Student* student) {
    int choice;

    do {
        system("cls");
        cout << endl << endl << endl << endl << endl << endl << endl;
        cc.printCyan("                                    ╔════════════════════════════════════════╗\n");
        cc.printCyan("                                    ║            "); cc.printYellow("  学生系统菜单"); cc.printCyan("              ║\n");
        cc.printCyan("                                    ╠════════════════════════════════════════╣\n");
        cc.printCyan("                                    ║    当前用户: "); cc.printGreen(username);
        for (int i = 0; i < 26 - username.length(); i++) cout << " ";
        cc.printCyan("║\n");
        cc.printCyan("                                    ╠════════════════════════════════════════╣\n");
        cc.printCyan("                                    ║  "); cc.printYellow("         1. "); cout << "开始答题                  "; cc.printCyan("║\n");
        cc.printCyan("                                    ║  "); cc.printYellow("         2. "); cout << "智能推题                  "; cc.printCyan("║\n");
        cc.printCyan("                                    ║  "); cc.printYellow("         3. "); cout << "查看答题记录              "; cc.printCyan("║\n");
        cc.printCyan("                                    ║  "); cc.printYellow("         4. "); cout << "查看错题本                "; cc.printCyan("║\n");
        cc.printCyan("                                    ║  "); cc.printRed("         0. "); cout << "退出登录                  "; cc.printCyan("║\n");
        cc.printCyan("                                    ╚════════════════════════════════════════╝\n");
        cout << endl;

        cout << "                                    请输入选择 (0-4): ";
        string input;
        getline(cin, input);

        if (input.empty() || !isdigit(input[0])) {
            print_error("请输入有效数字！");
            cout << "按任意键继续...";
            getchar();
            continue;
        }

        choice = stoi(input);

        switch (choice) {
        case 1: {
            vector<Question> questions = questionChoice(student);
            if (!questions.empty()) {
                startQuiz(questions, student);
            }
            break;
        }
        case 2: {
            print_header("智能推题模式");
            vector<Question> questions = questionChoice(student);
            if (!questions.empty()) {
                startQuiz(questions, student);
            }
            break;
        }
        case 3:
            view_test_records(username);
            break;
        case 4:
            view_wrong_questions(username);
            break;
        case 0:
            currentUser = "";
            print_success("已退出登录！");
            cout << "按任意键返回主菜单...";
            cin.get();
            return;
        default:
            print_error("无效选择，请重新输入！");
            cout << "按任意键继续...";
            getchar();
            break;
        }
    } while (true);
}
//  学生登录 
void student_login() {
    string username, password;
    int attempts = 3;

    while (attempts > 0) {
        print_header("学生登录");
        cout << "                                                     剩余尝试次数: " << attempts << endl << endl;
        cout << endl;
        cout << "                                           请输入 用户名: ";
        getline(cin, username);

        // 检查是否要返回主菜单
        if (username == "0") {
            return;
        }

        password = input_password_enhanced("                                           请输入 密  码: ");

        bool found = false;
        Student* loggedStudent = nullptr;

        for (auto& student : students) {
            if (student.username == username && student.password == password) {
                found = true;
                loggedStudent = &student;
                load_student_data(*loggedStudent);
                break;
            }
        }

        if (found) {
            print_success("登录成功！");
            cout << "欢迎回来，" << username << "！" << endl << endl;

            currentUser = username;
            student_menu(username, loggedStudent);
            return;
        }
        else {
            attempts--;
            if (attempts > 0) {
                print_error("用户名或密码错误！");
                cout << "按任意键重新输入（输入0返回主菜单）...";
                string input;
                getline(cin, input);
                if (input == "0") return;
            }
        }
    }

    print_error("登录失败，已超过最大尝试次数！");
    cout << "按任意键返回主菜单...";
    cin.get();
}
//  学生注册 
void student_register() {
    print_header("学生注册");
    cout << "                                      （输入0可随时返回主菜单）" << endl << endl;

    string username, password, confirm_password;

    while (true) {
        cout << "                                      请输入用户名 (4-16位字母数字): ";
        getline(cin, username);

        if (username == "0") return;

        if (!validate_username(username)) {
            print_error("                    用户名不符合要求！");
            continue;
        }

        if (check_student_exists(students, username)) {
            print_error("                    用户名已存在！");
        }
        else {
            break;
        }
    }

    while (true) {
        password = input_password_enhanced("                                      请输入密  码 (6-16位字母数字): ");
        if (password.empty()) return;

        if (!validate_password(password)) {
            print_error("                    密码不符合要求！");
            continue;
        }

        confirm_password = input_password_enhanced("                                      请确认密码: ");
        if (confirm_password.empty()) return;

        if (password != confirm_password) {
            print_error("两次输入的密码不一致！");
        }
        else {
            break;
        }
    }

    add_student(students, username, password);
    save_students(students);

    print_success("注册成功！");
    cout << "用户名: " << username << endl;
    cout << "请使用新账号登录系统。" << endl;

    cout << endl << "按任意键返回主菜单...";
    cin.get();
}

// 学生数据文件操作
void save_student_data(Student& student) {
    string filename = student.username + "_data.txt";
    ofstream file(filename);

    if (file) {
        for (const auto& pair : student.wrongQuestions) {
            string encrypted_id = (pair.first);
            file << encrypted_id << " " << pair.second << endl;
        }
        file.close();
    }
}

void load_student_data(Student& student) {
    string filename = student.username + "_data.txt";
    ifstream file(filename);

    student.wrongQuestions.clear();

    if (file) {
        string encrypted_qid;
        int count;
        while (file >> encrypted_qid >> count) {
            // 对题目ID进行解密
            string qid = (encrypted_qid);
            student.wrongQuestions[qid] = count;
        }
        file.close();
    }
}

// 题库选择与智能推题 
vector<Question> questionChoice(Student* student) {
    vector<Question> allQuestions;
    srand(static_cast<unsigned int>(time(0)));

    print_header("题库选择");

    cout << "请选择题库：" << endl << endl;
    print_menu_item(1, "第一章题库 - 基础语法");
    print_menu_item(2, "第二章题库 - 流程控制");
    print_menu_item(3, "第三章题库 - 数组与字符串");
    print_menu_item(4, "智能推题 - 根据掌握情况推荐");
    cout << endl;
    print_line('-', 60);
    cout << endl;

    cout << "请输入选择 (1-4): ";
    int Choice;
    cin >> Choice;
    cin.ignore();
    if (Choice == 0) {
        return vector<Question>();
    }

    // 添加题目数量选择
    int questionCount = 0;
    cout << "\n请选择题目数量: " << endl;
    cout << "1. 10题" << endl;
    cout << "2. 20题" << endl;
    cout << "3. 30题" << endl;
    cout << "4. 全部题目" << endl;
    cout << "5. 自定义数量" << endl;
    cout << "请选择 (1-5): ";

    int countChoice;
    cin >> countChoice;
    cin.ignore();

    switch (countChoice) {
    case 1: questionCount = 10; break;
    case 2: questionCount = 20; break;
    case 3: questionCount = 30; break;
    case 4: questionCount = 0; break; // 0表示全部题目
    case 5:
        cout << "请输入题目数量: ";
        cin >> questionCount;
        cin.ignore();
        if (questionCount <= 0) {
            questionCount = 10; // 默认10题
        }
        break;
    default:
        questionCount = 10; // 默认10题
        break;
    }

    vector<string> filenames = { "TiKu_1.txt", "TiKu_2.txt", "TiKu_3.txt" };
    vector<string> chapterNames = { "基础语法", "流程控制", "数组与字符串" };

    vector<Question> selectedQuestions;

    if (Choice >= 1 && Choice <= 3) {
        string filename = filenames[Choice - 1];
        print_info("正在加载 " + chapterNames[Choice - 1] + " 题库...");

        allQuestions = readQuestionsFromFile(filename);

        if (allQuestions.empty()) {
            print_error("题库加载失败！请检查题库文件是否存在或格式是否正确。");
            cout << "按任意键返回...";
            cin.get();
            return selectedQuestions;
        }

        // 关键修改：先处理错题逻辑，再截取数量
        if (student != nullptr && !student->wrongQuestions.empty()) {
            // 分离错题和其他题目
            vector<Question> wrongQuestions;
            vector<Question> otherQuestions;

            for (auto& q : allQuestions) {
                if (student->wrongQuestions.count(q.id) > 0) {
                    q.wrongCount = student->wrongQuestions[q.id];
                    wrongQuestions.push_back(q);
                }
                else {
                    otherQuestions.push_back(q);
                }
            }

            // 重新组合：错题在前，其他题目在后
            selectedQuestions = wrongQuestions;
            selectedQuestions.insert(selectedQuestions.end(),
                otherQuestions.begin(), otherQuestions.end());

            if (!wrongQuestions.empty()) {
                print_warning("为您优先安排了错题！");
            }
        }
        else {
            selectedQuestions = allQuestions;
        }

        // 关键修改：在错题处理后，再截取指定数量
        if (questionCount > 0 && questionCount < static_cast<int>(selectedQuestions.size())) {
            // 只保留前questionCount道题目
            selectedQuestions.resize(questionCount);
            print_success("已选择 " + to_string(questionCount) + " 道题目");
        }
        else if (questionCount > 0 && questionCount >= static_cast<int>(selectedQuestions.size())) {
            print_info("题库只有 " + to_string(selectedQuestions.size()) + " 道题目，将使用全部题目");
        }
        else {
            print_info("将使用全部 " + to_string(selectedQuestions.size()) + " 道题目");
        }


    }
    else if (Choice == 4) {
        if (student == nullptr) {
            print_error("智能推题需要先登录！");
            cout << "按任意键返回...";
            cin.get();
            return selectedQuestions;
        }

        print_header("智能推题");
        print_info("正在分析您的学习情况，为您推荐最适合的题目...");

        vector<Question> allChaptersQuestions;
        for (const auto& filename : filenames) {
            vector<Question> chapterQuestions = readQuestionsFromFile(filename);
            allChaptersQuestions.insert(allChaptersQuestions.end(),
                chapterQuestions.begin(),
                chapterQuestions.end());
        }

        if (allChaptersQuestions.empty()) {
            print_error("题库加载失败！");
            return selectedQuestions;
        }

        // 智能推题：使用用户选择的数量，如果没有选择则使用默认15题
        int recommendCount = (questionCount > 0) ? questionCount : 15;
        selectedQuestions = recommendQuestions(allChaptersQuestions, *student, recommendCount);

        print_success("已为您推荐 " + to_string(selectedQuestions.size()) + " 道题目");
        cout << "推荐依据：重难点系数 + 您的错题记录" << endl;

    }
    else {
        print_error("无效选择！");
        return selectedQuestions;
    }

    if (!selectedQuestions.empty()) {

        // 应用智能排序
        applySmartOrder(selectedQuestions);



        cout << endl << "是否预览题目？(y/n): ";
        char previewChoice;
        cin >> previewChoice;
        cin.ignore();

        if (previewChoice == 'y' || previewChoice == 'Y') {
            print_header("题目预览");

            int questionNumber = 1;
            int displayCount = min(10, static_cast<int>(selectedQuestions.size()));

            for (int i = 0; i < displayCount; i++) {
                const auto& q = selectedQuestions[i];
                cout << "第" << questionNumber << "题 (ID: " << q.id << ")" << endl;
                cout << "难度: " << q.difficulty << "/5  重要性: " << q.importance << "/5" << endl;
                cout << q.content << endl << endl;
                questionNumber++;
            }

            if (selectedQuestions.size() > 5) {
                cout << "... 还有 " << (selectedQuestions.size() - 5) << " 道题目" << endl;
            }

            cout << "共 " << selectedQuestions.size() << " 道题目" << endl;
            cout << endl << "按回车键开始答题...";
            cin.get();
        }
    }
    else {
        print_error("没有可用的题目！");
    }

    return selectedQuestions;
}

// =================== 智能推题算法 ===================
double calculateQuestionScore(const Question& q, Student& student) {
    double score = 0.0;

    score += q.difficulty * 0.4;
    score += q.importance * 0.3;

    if (student.wrongQuestions.count(q.id) > 0) {
        int wrongCount = student.wrongQuestions[q.id];
        double wrongFactor = 1.0 + min(0.5, wrongCount * 0.1);
        score *= wrongFactor;
    }

    return score;
}

vector<Question> recommendQuestions(vector<Question>& allQuestions, Student& student, int count) {
    if (allQuestions.empty()) return {};

    if (count <= 0) {
        count = 15; // 默认值
    }

    // 确保不超过题库总数
    count = min(count, static_cast<int>(allQuestions.size()));

    vector<pair<double, int>> questionScores;
    for (size_t i = 0; i < allQuestions.size(); i++) {
        double score = calculateQuestionScore(allQuestions[i], student);
        questionScores.push_back({ score, static_cast<int>(i) });
    }

    sort(questionScores.begin(), questionScores.end(),
        [](const pair<double, int>& a, const pair<double, int>& b) {
            return a.first > b.first;
        });

    vector<Question> recommended;
    int limit = min(count, static_cast<int>(questionScores.size()));
    for (int i = 0; i < limit; i++) {
        recommended.push_back(allQuestions[questionScores[i].second]);
    }

    return recommended;
}

// =================== 开始答题 ===================
void startQuiz(vector<Question>& questions, Student* student) {
    if (questions.empty()) {
        cc.printRed("题库为空，无法开始答题！\n");
        system("pause");
        return;
    }

    // 显示选择的题目数量
    cout << "本次答题共有 " << questions.size() << " 道题目" << endl;
    int total = questions.size();
    int correct = 0;
    vector<string> wrongInThisSession;
    vector<bool> results(total, false);
    vector<WrongQuestionItem> wrongQuestions;

    Student* user = student;
    if (!user && !currentUser.empty()) {
        for (auto& s : students) {
            if (s.username == currentUser) {
                user = &s;
                break;
            }
        }
    }

    // 如果是登录用户，预先加载错题本
    string username = user ? user->username : "guest";
    if (user) {
        wrongQuestions = load_wrong_questions(username);
    }

    print_header("开始答题");
    cout << "共有 " << total << " 道题目，按回车键开始...";
    cin.get();

    // 答题循环
    for (int i = 0; i < total; ++i) {
        Question& q = questions[i];

        // 记录这道题被看到过
        if (user) {
            user->lastSeen[q.id] = time(nullptr);
        }

        // 清屏并显示进度条和题目
        system("cls");

        // 显示进度信息
        cout << "\n";
        cc.printCyan("答题进度：");
        cout << i + 1 << "/" << total;

        // 显示正确率
        if (i > 0) {
            int correctSoFar = 0;
            for (int j = 0; j < i; j++) {
                if (results[j]) correctSoFar++;
            }
            double rate = (double)correctSoFar / i * 100;
            cout << "    正确率：";
            if (rate >= 90) cc.printGreen(to_string((int)rate) + "%");
            else if (rate >= 70) cc.printYellow(to_string((int)rate) + "%");
            else if (rate >= 60) cout << to_string((int)rate) << "%";
            else cc.printRed(to_string((int)rate) + "%");
        }
        cout << "\n";

        // 题目显示区域
        print_line('-', 60);
        cout << "\n\n";

        cout << "第 " << (i + 1) << " 题 (ID: " << q.id << ")\n";
        cout << "难度: " << q.difficulty << "/5    重要性: " << q.importance << "/5\n\n";

        // 显示题目内容
        cout << "  " << q.content << "\n\n";

        // 显示选项
        if (!q.optionA.empty()) cout << "  " << q.optionA << "\n";
        if (!q.optionB.empty()) cout << "  " << q.optionB << "\n";
        if (!q.optionC.empty()) cout << "  " << q.optionC << "\n";
        if (!q.optionD.empty()) cout << "  " << q.optionD << "\n";

        cout << "\n";
        print_line('-', 60);
        cout << "\n";

        // 获取用户答案
        string ans;
        while (true) {
            cout << "请输入答案 (A/B/C/D, 输入Q退出): ";
            getline(cin, ans);
            transform(ans.begin(), ans.end(), ans.begin(), ::toupper);

            if (ans == "Q") {
                cout << "确定要退出吗？(y/n): ";
                string confirm;
                getline(cin, confirm);
                if (confirm == "y" || confirm == "Y") {
                    print_warning("答题已中断，本次答题记录不会被保存。");
                    cout << "按回车键返回主菜单...";
                    cin.get();
                    return;
                }
                else {
                    continue;
                }
            }

            if (ans == "A" || ans == "B" || ans == "C" || ans == "D") {
                break;
            }
            else {
                print_error("无效输入，请输入A、B、C或D！");
            }
        }

        // 检查答案
        bool isCorrect = false;
        if (ans == q.answer) {
            correct++;
            isCorrect = true;
            cc.printGreen("\n✓ 回答正确！\n\n");

            // 如果是登录用户且这道题在错题本中，移除它（因为答对了）
            if (user) {
                // 查找并移除错题
                auto it = wrongQuestions.begin();
                while (it != wrongQuestions.end()) {
                    if (it->questionId == q.id) {
                        it = wrongQuestions.erase(it);
                        break;
                    }
                    else {
                        ++it;
                    }
                }
            }
        }
        else {
            cc.printRed("\n✗ 回答错误！\n");
            cout << "正确答案是: " << q.answer << "\n\n";
            wrongInThisSession.push_back(q.id);

            // 记录错题到学生数据结构
            if (user) {
                user->wrongCount[q.id]++;
                user->wrongQuestions[q.id]++;
                save_student_data(*user);
            }

            // 如果是登录用户，添加到错题本
            if (user) {
                WrongQuestionItem wrongItem;
                wrongItem.questionId = q.id;
                wrongItem.questionContent = q.content;
                wrongItem.userAnswer = ans;
                wrongItem.correctAnswer = q.answer;
                wrongItem.testTime = getCurrentTime();

                // 检查是否已经存在相同的错题
                bool exists = false;
                for (auto& item : wrongQuestions) {
                    if (item.questionId == q.id) {
                        // 更新已有的错题
                        item.userAnswer = ans;
                        item.correctAnswer = q.answer;
                        item.testTime = getCurrentTime();
                        exists = true;
                        break;
                    }
                }

                // 如果不存在，添加新错题
                if (!exists) {
                    wrongQuestions.push_back(wrongItem);
                }
            }
        }

        // 更新结果数组
        results[i] = isCorrect;

        cout << "按回车键继续下一题...";
        cin.get();

        // 清屏准备下一题
        if (i < total - 1) {
            system("cls");
        }
    }

    // 答题完成，保存错题本（仅限登录用户）
    if (user) {
        save_wrong_questions(username, wrongQuestions);
    }

    // 保存答题记录
    double accuracy = (double)correct / total * 100;
    TestRecord record;
    record.username = username;
    record.testTime = getCurrentTime();
    record.chapter = "综合练习";
    record.totalQuestions = total;
    record.correctAnswers = correct;
    record.accuracy = accuracy;
    record.wrongQuestions = wrongInThisSession;

    save_test_record(record);

    // 显示最终结果
    system("cls");
    print_header("答题完成");

    // 显示统计信息
    cout << "\n";
    cout << "                                       答题统计\n";
    print_line('=', 40);
    cout << "  总题数: " << total << "\n";
    cout << "  答对数: " << correct << "\n";
    cout << "  错误数: " << (total - correct) << "\n";
    cout << "  正确率: ";

    if (accuracy >= 90) {
        cc.printGreen(to_string(accuracy) + "%\n");
        print_success("太强了！接近满分！您已经非常优秀了。");
        cout << "建议：可以尝试更难的题目或帮助同学解答疑问。" << endl;
    }
    else if (accuracy >= 80) {
        cc.printGreen(to_string(accuracy) + "%\n");
        print_success("优秀！您已经很好地掌握了这些知识点。");
        cout << "建议：可以挑战更高难度的题目。" << endl;
    }
    else if (accuracy >= 70) {
        cc.printYellow(to_string(accuracy) + "%\n");
        print_warning("良好！基本掌握，但有提升空间。");
        cout << "建议：重点复习错题，巩固薄弱环节。" << endl;
    }
    else if (accuracy >= 60) {
        cc.printYellow(to_string(accuracy) + "%\n");
        print_warning("及格！需要加强学习。");
        cout << "建议：系统复习相关章节，多做练习题。" << endl;
    }
    else {
        cc.printRed(to_string(accuracy) + "%\n");
        print_error("需努力！知识点掌握不牢固。");
        cout << "建议：重新学习相关章节，从基础开始巩固。" << endl;
    }

    // 显示错题
    if (!wrongInThisSession.empty()) {
        cout << "\n";
        print_line('-', 40);
        cc.printRed("本次错题列表：\n");
        for (const string& id : wrongInThisSession) {
            // 查找并显示错题内容
            for (const auto& q : questions) {
                if (q.id == id) {
                    cout << "  ID: " << q.id << " - " << q.content.substr(0, 40);
                    if (q.content.length() > 40) cout << "...";
                    cout << "\n";
                    break;
                }
            }
        }
        cout << "\n";
        print_warning("建议重点复习这些题目！");
    }

    cout << "\n";
    print_line('=', 60);

    // 如果用户已登录，提示查看错题本
    if (user) {
        cout << "\n";
        print_info("您的错题已保存到错题本，可在学生菜单中查看。");
    }

    cout << "\n按回车键返回...";
    cin.get();
}
// =================== 读取题目文件 ===================
vector<Question> readQuestionsFromFile(const string& filename) {
    vector<Question> result;
    ifstream file(filename);

    if (!file) {
        cerr << "无法打开文件: " << filename << endl;
        return result;
    }

    string line;
    int lineNum = 0;
    Question q;

    while (getline(file, line)) {
        lineNum++;

        switch (lineNum % 9) {  // 每9行一个完整题目
        case 1: q.id = line; break;
        case 2: q.content = line; break;
        case 3: q.optionA = line; break;
        case 4: q.optionB = line; break;
        case 5: q.optionC = line; break;
        case 6: q.optionD = line; break;
        case 7: q.answer = line; break;
        case 8:
            // 解析难度和重要性
        {
            size_t comma = line.find(',');
            if (comma != string::npos) {
                q.difficulty = stoi(line.substr(0, comma));
                q.importance = stoi(line.substr(comma + 1));
            }
            else {
                q.difficulty = stoi(line);
                q.importance = 3;
            }
        }
        break;
        case 0:  // 第9行：错题次数（可选）
            try {
                q.wrongCount = stoi(line);
            }
            catch (...) {
                q.wrongCount = 0;
            }
            result.push_back(q);
            q = Question();  // 重置
            break;
        }
    }

    // 如果文件结束但还有未添加的题目
    if (lineNum % 9 != 0) {
        result.push_back(q);
    }

    return result;
}
// =================== 验证函数 ===================
bool validate_username(const string& username) {
    if (username.empty() || username.length() > 16 || username.length() < 4) {
        return false;
    }

    for (char c : username) {
        if (!isalnum(c)) {
            return false;
        }
    }

    return true;
}

bool validate_password(const string& password) {
    if (password.empty() || password.length() > 16 || password.length() < 6) {
        return false;
    }

    for (char c : password) {
        if (!isalnum(c)) {
            return false;
        }
    }

    return true;
}

bool validate_encrypted_password(const string& encrypted_password) {
    // 加密后的密码可能包含不可打印字符，需要更宽松的验证
    if (encrypted_password.empty() || encrypted_password.length() > 16) {
        return false;
    }

    // 加密后的字符可能在ASCII 0-127范围内，允许所有可打印字符
    for (char c : encrypted_password) {
        if (c < 0 || c > 127) {
            return false;  // 非ASCII字符
        }
    }

    return true;
}

// =================== 其他辅助函数 ===================
// =================== 智能推题核心函数 ===================


// =================== 每题一块红绿进度条（完美版）===================

// =================== 完整 startQuiz（含进度条 + 智能记录）===================
// =================== 获取当前时间 ===================
string getCurrentTime() {
    time_t now = time(0);
    tm localtm;

    localtime_s(&localtm, &now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", &localtm);
    return string(buffer);
}

// =================== 保存答题记录 ===================
void save_test_record(const TestRecord& record) {
    string filename = "test_records_" + record.username + ".txt";
    ofstream file(filename, ios::app);  // 追加模式

    if (!file) {
        cerr << "无法保存答题记录！" << endl;
        return;
    }

    file << "测试时间: " << record.testTime << endl;
    file << "章节: " << record.chapter << endl;
    file << "总题数: " << record.totalQuestions << endl;
    file << "答对题数: " << record.correctAnswers << endl;
    file << "正确率: " << fixed << setprecision(1) << record.accuracy << "%" << endl;

    if (!record.wrongQuestions.empty()) {
        file << "错题ID: ";
        for (size_t i = 0; i < record.wrongQuestions.size(); i++) {
            file << (record.wrongQuestions[i]);
            if (i < record.wrongQuestions.size() - 1) file << ", ";
        }
        file << endl;
    }

    file << "--------------------------------" << endl;
    file.close();
}

// =================== 查看答题记录 ===================
void view_test_records(const string& username) {
    print_header("答题记录");
    cout << "用户: " << username << endl;
    print_line('-', 40);
    cout << endl;

    string filename = "test_records_" + username + ".txt";
    ifstream file(filename);

    if (!file) {
        print_warning("暂无答题记录。");
    }
    else {
        string line;
        int recordCount = 0;

        while (getline(file, line)) {
            if (line.find("测试时间: ") == 0) {
                string encrypted_time = line.substr(8);
                string decrypted_time = encrypted_time;
                cout << "测试时间: " << decrypted_time << endl;
            }
            else if (line.find("章节: ") == 0) {
                string encrypted_chapter = line.substr(5);
                string decrypted_chapter = encrypted_chapter;
                cout << "章节: " << decrypted_chapter << endl;
            }
            else if (line.find("错题ID: ") == 0) {
                string encrypted_ids = line.substr(7);
                cout << "错题ID: ";
                stringstream ss(encrypted_ids);
                string encrypted_id;
                while (getline(ss, encrypted_id, ',')) {
                    if (!encrypted_id.empty()) {
                        string decrypted_id = encrypted_id;
                        cout << decrypted_id;
                        if (ss.peek() != EOF) cout << ", ";
                    }
                }
                cout << endl;
            }
            else {
                cout << line << endl;
            }

            if (line.find("--------------------------------") != string::npos) {
                recordCount++;
                cout << endl;
            }
        }

        if (recordCount == 0) {
            print_warning("暂无答题记录。");
        }
        else {
            cout << "共找到 " << recordCount << " 条答题记录。" << endl;
        }

        file.close();
    }

    cout << "\n按任意键返回学生菜单...";
    cin.get();
}

// =================== 更新错题本 ===================
void update_wrong_questions(const string& username, const vector<string>& wrongQuestionIds,
    const vector<Question>& allQuestions, const vector<string>& userAnswers,
    const vector<string>& correctAnswers, const string& testTime) {

    // 加载现有错题本
    vector<WrongQuestionItem> wrongQuestions = load_wrong_questions(username);

    // 创建查找表：题目ID -> 题目内容
    map<string, Question> questionMap;
    for (const auto& q : allQuestions) {
        questionMap[q.id] = q;
    }

    // 更新错题本
    for (size_t i = 0; i < wrongQuestionIds.size(); i++) {
        string questionId = wrongQuestionIds[i];
        string userAnswer = userAnswers[i];
        string correctAnswer = correctAnswers[i];

        // 检查是否已在错题本中
        bool found = false;
        for (auto& item : wrongQuestions) {
            if (item.questionId == questionId) {
                // 更新已有的错题记录
                item.userAnswer = userAnswer;
                item.correctAnswer = correctAnswer;
                item.testTime = testTime;
                found = true;
                break;
            }
        }

        if (!found && questionMap.find(questionId) != questionMap.end()) {
            // 添加新的错题记录
            WrongQuestionItem newItem;
            newItem.questionId = questionId;
            newItem.questionContent = questionMap[questionId].content;
            newItem.userAnswer = userAnswer;
            newItem.correctAnswer = correctAnswer;
            newItem.testTime = testTime;
            wrongQuestions.push_back(newItem);
        }
    }

    // 移除已经答对的题目
    vector<WrongQuestionItem> updatedWrongQuestions;
    for (const auto& item : wrongQuestions) {
        // 检查这个题目在这次测试中是否做对了
        bool shouldKeep = true;
        for (size_t i = 0; i < wrongQuestionIds.size(); i++) {
            if (wrongQuestionIds[i] == item.questionId) {
                // 如果这次做错了，保留
                shouldKeep = true;
                break;
            }
        }

        if (shouldKeep) {
            updatedWrongQuestions.push_back(item);
        }
    }

    // 保存更新后的错题本
    save_wrong_questions(username, updatedWrongQuestions);
}

// =================== 加载错题本 ===================
vector<WrongQuestionItem> load_wrong_questions(const string& username) {
    vector<WrongQuestionItem> wrongQuestions;
    string filename = "wrong_questions_" + username + ".txt";
    ifstream file(filename);

    if (!file) {
        return wrongQuestions;
    }

    string line;
    WrongQuestionItem currentItem;
    bool readingQuestion = false;
    int lineInBlock = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        if (line.find("题目ID: ") == 0) {
            if (readingQuestion) {
                wrongQuestions.push_back(currentItem);
                currentItem = WrongQuestionItem();
            }
            string encrypted_id = line.substr(8);
            currentItem.questionId = encrypted_id;
            lineInBlock = 1;
            readingQuestion = true;
        }
        else if (line.find("题目内容: ") == 0 && readingQuestion && lineInBlock == 1) {
            string encrypted_content = line.substr(10);
            currentItem.questionContent = encrypted_content;
            lineInBlock = 2;
        }
        else if (line.find("你的答案: ") == 0 && readingQuestion && lineInBlock == 2) {
            string encrypted_answer = line.substr(10);
            currentItem.userAnswer = encrypted_answer;
            lineInBlock = 3;
        }
        else if (line.find("正确答案: ") == 0 && readingQuestion && lineInBlock == 3) {
            string encrypted_correct = line.substr(10);
            currentItem.correctAnswer = encrypted_correct;
            lineInBlock = 4;
        }
        else if (line.find("错题时间: ") == 0 && readingQuestion && lineInBlock == 4) {
            string encrypted_time = line.substr(11);
            currentItem.testTime = encrypted_time;
            lineInBlock = 5;
        }
        else if (line.find("========") != string::npos && readingQuestion && lineInBlock == 5) {
            wrongQuestions.push_back(currentItem);
            currentItem = WrongQuestionItem();
            readingQuestion = false;
            lineInBlock = 0;
        }
    }

    // 添加最后一个错题
    if (readingQuestion) {
        wrongQuestions.push_back(currentItem);
    }

    file.close();
    return wrongQuestions;
}

// =================== 保存错题本 ===================
void save_wrong_questions(const string& username, const vector<WrongQuestionItem>& wrongQuestions) {
    string filename = "wrong_questions_" + username + ".txt";
    ofstream file(filename);

    if (!file) {
        cerr << "无法保存错题本！" << endl;
        return;
    }

    for (const auto& item : wrongQuestions) {
        file << "题目ID: " << item.questionId << endl;
        file << "题目内容: " << item.questionContent << endl;
        file << "你的答案: " << item.userAnswer << endl;
        file << "正确答案: " << item.correctAnswer << endl;
        file << "错题时间: " << item.testTime << endl;
        file << "====================================" << endl;
    }

    file.close();
}

// =================== 查看错题本 ===================
void view_wrong_questions(const string& username) {
    int choice;

    do {
        print_header("错题本管理");
        cout << "用户: " << username << endl;
        print_line('-', 40);
        cout << endl;

        vector<WrongQuestionItem> wrongQuestions = load_wrong_questions(username);

        if (wrongQuestions.empty()) {
            print_warning("暂无错题记录。继续努力！");
        }
        else {
            cout << "共找到 " << wrongQuestions.size() << " 道错题：" << endl;
            print_line('-', 40);

            for (size_t i = 0; i < wrongQuestions.size(); i++) {
                cout << "\n错题 " << i + 1 << ":" << endl;
                cout << "题目ID: " << wrongQuestions[i].questionId << endl;
                cout << "题目: " << wrongQuestions[i].questionContent << endl;
                cout << "你的答案: " << wrongQuestions[i].userAnswer << endl;
                cout << "正确答案: " << wrongQuestions[i].correctAnswer << endl;
                cout << "错题时间: " << wrongQuestions[i].testTime << endl;
                cout << "---------------------------" << endl;
            }
        }

        cout << endl;
        print_line('=', 40);
        print_menu_item(1, "删除所有错题");
        print_menu_item(2, "重新查看错题");
        print_menu_item(0, "返回学生菜单");
        cout << "                                                    请输入选择: ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
        {
            cout << "确认删除所有错题吗？(y/n): ";
            char confirm;
            cin >> confirm;
            cin.ignore();

            if (confirm == 'y' || confirm == 'Y') {
                string filename = "wrong_questions_" + username + ".txt";
                if (remove(filename.c_str()) == 0) {
                    print_success("已删除所有错题记录！");
                }
                else {
                    print_error("删除失败！");
                }
                cout << "按任意键继续...";
                cin.get();
            }
        }
        break;
        case 2:
            // 继续循环重新显示
            break;
        case 0:
            return;
        default:
            print_error("无效选择！");
            break;
        }
    } while (choice != 0);
}
void admin_login() {



    string a_username, a_password;
    int attempts = 3;

    while (attempts > 0) {
        print_header("管理员登录");
        cout << "                                                     剩余尝试次数: " << attempts << endl << endl;

        cout << "                              请输入账户 (输入0返回主菜单): ";
        getline(cin, a_username);

        if (a_username == "0") return;

        a_password = input_password_enhanced("                                                请输入密码: ");

        bool login_success = false;
        for (const auto& admin : admins) {
            if (admin.a_username == a_username && admin.a_password == a_password) {
                login_success = true;
                break;
            }
        }

        if (login_success) {
            print_success("登录成功！");
            cout << "                                                     欢迎管理员 " << a_username << "!" << endl;
            cout << "按任意键继续...";
            getchar();
            admin_menu(a_username);
            return;
        }
        else {
            attempts--;
            if (attempts > 0) {
                print_error("用户名或密码错误！");
                cout << "按任意键重新输入...";
                getchar();
            }
        }
    }

    print_error("登录失败！已超过最大尝试次数。");
    cout << "按任意键返回主菜单...";
    getchar();
}
// 管理员注册
// 管理员注册函数（已存在，但需要完善）
void admin_register() {

    // 动态密码验证
    if (!dynamic_password_auth()) {
        return;
    }

    print_header("管理员注册");

    string a_username, a_password, confirm_a_password;

    // 输入用户名
    while (true) {
        cout << "请输入管理员用户名 (4-16位字母数字，输入0返回主菜单): ";
        getline(cin, a_username);

        if (a_username == "0") return;

        if (!validate_a_username(a_username)) {
            print_error("用户名不符合要求！请重新输入。");
            continue;
        }

        if (check_admin_exists(admins, a_username)) {
            print_error("用户名已存在！");
            cout << "是否重新输入？(y/n): ";
            string choice;
            getline(cin, choice);
            if (choice == "y" || choice == "Y") {
                continue;
            }
            else {
                return;
            }
        }
        else {
            break;
        }
    }

    // 输入密码
    while (true) {
        cout << "请输入密码 (6-16位字母数字): ";
        // 使用增强的密码输入函数，显示星号
        a_password = input_password_enhanced("");

        if (!validate_a_password(a_password)) {
            print_error("密码不符合要求！请重新输入。");
            continue;
        }

        cout << "请确认密码: ";
        confirm_a_password = input_password_enhanced("");

        if (a_password != confirm_a_password) {
            print_error("两次输入的密码不一致！");
        }
        else {
            break;
        }
    }

    // 确认注册
    cout << "\n请确认注册信息：" << endl;
    cout << "用户名: " << a_username << endl;
    cout << "密码: " << string(a_password.length(), '*') << endl;
    cout << "是否确认注册？(y/n): ";
    string confirm;
    getline(cin, confirm);

    if (confirm == "y" || confirm == "Y") {
        // 添加管理员并保存到文件
        add_admin(admins, a_username, a_password);
        save_admins(admins);

        print_success("管理员注册成功！");
        cout << "用户名: " << a_username << endl;
        cout << "请使用新账号登录系统。" << endl;

        // 显示所有管理员账号（可选）
        cout << "\n当前所有管理员账号：" << endl;
        cout << "======================" << endl;
        for (const auto& admin : admins) {
            cout << "用户名: " << admin.a_username << endl;
        }
        cout << "======================" << endl;
    }
    else {
        print_warning("已取消注册。");
    }

    cout << "\n按任意键返回主菜单...";
    cin.get();
}
void admin_menu(const string& username) {
    int choice;

    do {
        print_header("管理员菜单");
        cout << "                                                    当前管理员: " << username << endl;
        print_line('-', 60);

        cout << endl;
        print_menu_item(1, "显示学生信息");
        print_menu_item(2, "基本信息管理");
        print_menu_item(3, "学生成绩管理");
        print_menu_item(4, "题库模块管理");
        print_menu_item(0, "退出登录");
        print_line('=', 60);
        cout << endl;

        cout << "                                                    请输入选择 (0-4): ";

        string input;
        getline(cin, input);

        // 检查输入是否为数字
        if (input.empty() || !isdigit(input[0])) {
            print_error("请输入有效数字！");
            continue;
        }

        choice = stoi(input);

        switch (choice) {
        case 1:
            display_student_info();
            break;
        case 2:
            manage_basic_info();
            break;
        case 3:
            manage_student_scores();
            break;
        case 4:
            manage_question_bank();
            break;
        case 0:
            print_success("已退出管理员登录！");
            cout << "按任意键返回主菜单...";
            getchar();
            return;
        default:
            print_error("无效选择，请重新输入！");
            cout << "按任意键继续...";
            getchar();
            break;
        }
    } while (true);
}
// 管理员顶层菜单函数
void menuKey() {
    system("cls");
    print_header("管理员菜单");

    cc.printGreen("                                    ╔════════════════════════════════════════╗\n");
    cc.printGreen("                                    ║            "); cc.printCyan("  管理系统主菜单"); cc.printGreen("              ║\n");
    cc.printGreen("                                    ╠════════════════════════════════════════╣\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         2. "); cout << "基本信息管理              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         3. "); cout << "学生成绩管理              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         4. "); cout << "题库模块管理              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printRed("         0. "); cout << "退出登录                  "; cc.printGreen("║\n");
    cc.printGreen("                                    ╚════════════════════════════════════════╝\n");
}

void menuKey_Base() {
    system("cls");
    print_header("基本信息管理");

    cc.printGreen("                                    ╔════════════════════════════════════════╗\n");
    cc.printGreen("                                    ║            "); cc.printCyan("  基本信息管理"); cc.printGreen("              ║\n");
    cc.printGreen("                                    ╠════════════════════════════════════════╣\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         1. "); cout << "插入学生信息              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         2. "); cout << "删除学生信息              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         3. "); cout << "修改学生信息              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printRed("         0. "); cout << "返回上层菜单              "; cc.printGreen("║\n");
    cc.printGreen("                                    ╚════════════════════════════════════════╝\n");
}

void menuKey_Score() {
    system("cls");
    print_header("学生成绩管理");

    cc.printGreen("                                    ╔════════════════════════════════════════╗\n");
    cc.printGreen("                                    ║            "); cc.printCyan("  学生成绩管理"); cc.printGreen("              ║\n");
    cc.printGreen("                                    ╠════════════════════════════════════════╣\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         1. "); cout << "查看学生成绩              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         2. "); cout << "搜索学生成绩              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         3. "); cout << "成绩统计分析              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         4. "); cout << "导出成绩报表              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printRed("         0. "); cout << "返回上层菜单              "; cc.printGreen("║\n");
    cc.printGreen("                                    ╚════════════════════════════════════════╝\n");
}

void menuKey_Bank() {
    system("cls");
    print_header("题库模块管理");

    cc.printGreen("                                    ╔════════════════════════════════════════╗\n");
    cc.printGreen("                                    ║            "); cc.printCyan("  题库模块管理"); cc.printGreen("              ║\n");
    cc.printGreen("                                    ╠════════════════════════════════════════╣\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         1. "); cout << "查看题目信息              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         2. "); cout << "插入题目                  "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         3. "); cout << "批量插入题目              "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         4. "); cout << "删除题目                  "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printYellow("         5. "); cout << "修改题目                  "; cc.printGreen("║\n");
    cc.printGreen("                                    ║  "); cc.printRed("         0. "); cout << "返回上层菜单              "; cc.printGreen("║\n");
    cc.printGreen("                                    ╚════════════════════════════════════════╝\n");
}
// 显示学生信息
void display_student_info() {
    cout << "\033c";
    cout << "\n========== 学生信息列表 ==========" << endl;

    if (students.empty()) {
        cout << "暂无学生信息。" << endl;
    }
    else {
        cout << left << setw(15) << "用户名" << setw(20) << "密码" << endl;
        cout << "--------------------------------" << endl;

        for (const auto& student : students) {
            cout << left << setw(15) << student.username
                << setw(20) << student.password << endl;
        }
        cout << "\n共 " << students.size() - 1 << " 名学生" << endl;
    }

    cout << "\n按任意键返回...";
    getchar();
}

// 基本信息管理
void manage_basic_info() {
    int choice;

    do {
        print_header("基本信息管理");

        cout << endl;
        print_menu_item(1, "插入学生信息");
        print_menu_item(2, "删除学生信息");
        print_menu_item(3, "修改学生信息");
        print_menu_item(0, "返回上一级");
        print_line('=', 60);
        cout << endl;

        cout << "                                                    请输入选择 (0-3): ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            insert_student_info();
            break;
        case 2:
            delete_student_info();
            break;
        case 3:
            modify_student_info();
            break;
        case 0:
            return;
        default:
            print_error("无效选择，请重新输入！");
            cout << "按任意键继续...";
            getchar();
            break;
        }
    } while (true);
}

// 学生成绩管理
// 学生成绩管理
void manage_student_scores() {
    int choice;

    do {
        menuKey_Score();
        cout << "                                                    请输入选择 (0-4): ";

        string input;
        getline(cin, input);

        if (input.empty() || !isdigit(input[0])) {
            print_error("请输入有效数字！");
            cout << "按任意键继续...";
            getchar();
            continue;
        }

        choice = stoi(input);

        switch (choice) {
        case 1:
            view_all_student_scores();
            break;
        case 2:
            search_student_scores();
            break;
        case 3:
            analyze_student_scores();
            break;
        case 4:
            export_student_scores();
            break;
        case 0:
            return;
        default:
            print_error("无效选择，请重新输入！");
            cout << "按任意键继续...";
            getchar();
            break;
        }
    } while (true);
}

// 1. 查看所有学生成绩
void view_all_student_scores() {
    print_header("学生成绩查询");

    cout << "正在收集所有学生成绩数据..." << endl;

    // 获取所有学生用户名
    vector<string> studentNames;
    for (const auto& student : students) {
        if (student.username != "admin") { // 排除管理员账户
            studentNames.push_back(student.username);
        }
    }

    if (studentNames.empty()) {
        print_warning("暂无学生数据！");
        cout << "按任意键返回...";
        getchar();
        return;
    }

    // 收集所有学生成绩
    vector<StudentRecord> allRecords;
    for (const auto& username : studentNames) {
        vector<StudentRecord> userRecords = load_student_records(username);
        allRecords.insert(allRecords.end(), userRecords.begin(), userRecords.end());
    }

    if (allRecords.empty()) {
        print_warning("暂无学生成绩记录！");
        cout << "按任意键返回...";
        getchar();
        return;
    }

    // 显示成绩统计
    cout << "\n════════════════════ 成绩总览 ════════════════════" << endl;
    cout << left << setw(15) << "用户名"
        << setw(15) << "测试次数"
        << setw(10) << "平均分"
        << setw(10) << "最高分"
        << setw(10) << "最低分" << endl;
    cout << string(60, '=') << endl;

    for (const auto& username : studentNames) {
        vector<StudentRecord> userRecords = load_student_records(username);
        if (!userRecords.empty()) {
            double totalScore = 0;
            double maxScore = 0;
            double minScore = 100;
            int testCount = userRecords.size();

            for (const auto& record : userRecords) {
                totalScore += record.accuracy;
                if (record.accuracy > maxScore) maxScore = record.accuracy;
                if (record.accuracy < minScore) minScore = record.accuracy;
            }

            double avgScore = totalScore / testCount;

            cout << left << setw(15) << username.substr(0, 14)
                << setw(15) << testCount
                << setw(10) << fixed << setprecision(1) << avgScore << "%"
                << setw(10) << fixed << setprecision(1) << maxScore << "%"
                << setw(10) << fixed << setprecision(1) << minScore << "%" << endl;
        }
    }

    // 显示详细记录
    cout << "\n════════════════════ 详细记录 ════════════════════" << endl;
    cout << left << setw(15) << "用户名"
        << setw(20) << "测试时间"
        << setw(10) << "章节"
        << setw(8) << "题数"
        << setw(8) << "正确"
        << setw(10) << "正确率" << endl;
    cout << string(81, '=') << endl;

    // 按时间排序（最近的在前）
    sort(allRecords.begin(), allRecords.end(), [](const StudentRecord& a, const StudentRecord& b) {
        return a.testTime > b.testTime;
        });

    int count = 0;
    for (const auto& record : allRecords) {
        if (count >= 50) { // 只显示最近的50条记录
            cout << "\n... 还有 " << (allRecords.size() - 50) << " 条记录未显示" << endl;
            break;
        }

        string displayTime = record.testTime;
        if (displayTime.length() > 19) displayTime = displayTime.substr(0, 19);

        string displayChapter = record.chapter;
        if (displayChapter.length() > 8) displayChapter = displayChapter.substr(0, 15) + "...";

        cout << left << setw(15) << record.username.substr(0, 14)
            << setw(20) << displayTime
            << setw(10) << displayChapter
            << setw(8) << record.totalQuestions
            << setw(8) << record.correctAnswers
            << setw(10) << fixed << setprecision(1) << record.accuracy << "%";

        // 根据成绩显示不同颜色
        if (record.accuracy >= 90) cc.printGreen("优秀");
        else if (record.accuracy >= 70) cc.printYellow("良好");
        else if (record.accuracy >= 60) cout << "及格";
        else cc.printRed("不及格");

        cout << endl;
        count++;
    }

    cout << "\n══════════════════════════════════════════════════" << endl;
    cout << "备注: 优秀(≥90%)  良好(≥70%)  及格(≥60%)  不及格(<60%)" << endl;
    cout << "\n按任意键返回...";
    getchar();
}

// 2. 搜索学生成绩
void search_student_scores() {
    print_header("搜索学生成绩");

    int search_choice;
    cout << "请选择搜索方式：" << endl;
    cout << "1. 精确搜索（输入完整用户名）" << endl;
    cout << "2. 模糊搜索（输入部分用户名）" << endl;
    cout << "0. 返回" << endl;
    cout << "请选择 (0-2): ";
    cin >> search_choice;
    cin.ignore();

    if (search_choice == 0) return;
    if (search_choice == 1) {//精确搜索
        string searchKey;
        cout << "请输入要搜索的学生用户名（输入'*'查看所有）: ";
        getline(cin, searchKey);

        vector<StudentRecord> searchResults;

        if (searchKey == "*") {
            // 搜索所有学生
            for (const auto& student : students) {
                if (student.username != "admin") {
                    vector<StudentRecord> records = load_student_records(student.username);
                    searchResults.insert(searchResults.end(), records.begin(), records.end());
                }
            }
        }
        else {
            // 搜索特定学生
            bool found = false;
            for (const auto& student : students) {
                if (student.username == searchKey) {
                    searchResults = load_student_records(searchKey);
                    found = true;
                    break;
                }
            }

            if (!found) {
                print_error("未找到该学生！");
                cout << "按任意键返回...";
                getchar();
                return;
            }
        }

        if (searchResults.empty()) {
            print_warning("未找到相关成绩记录！");
            cout << "按任意键返回...";
            getchar();
            return;
        }

        // 显示搜索结果
        cout << "\n══════════════════ 搜索结果 ══════════════════" << endl;
        cout << left << setw(15) << "用户名"
            << setw(20) << "测试时间"
            << setw(10) << "章节"
            << setw(8) << "题数"
            << setw(8) << "正确"
            << setw(10) << "正确率" << endl;
        cout << string(81, '=') << endl;

        for (const auto& record : searchResults) {
            string displayTime = record.testTime;
            if (displayTime.length() > 19) displayTime = displayTime.substr(0, 19);

            string displayChapter = record.chapter;
            if (displayChapter.length() > 8) displayChapter = displayChapter.substr(0, 8) + "...";

            cout << left << setw(15) << record.username.substr(0, 14)
                << setw(20) << displayTime
                << setw(10) << displayChapter
                << setw(8) << record.totalQuestions
                << setw(8) << record.correctAnswers
                << setw(10) << fixed << setprecision(1) << record.accuracy << "%";

            if (record.accuracy >= 90) cc.printGreen(" ✓");
            else if (record.accuracy >= 70) cc.printYellow(" ✓");
            else if (record.accuracy >= 60) cout << " ○";
            else cc.printRed(" ✗");

            cout << endl;
        }

        cout << "\n共找到 " << searchResults.size() << " 条记录" << endl;
        cout << "按任意键返回...";
        getchar();
    }
    if (search_choice == 2) {//模糊搜索

        string search_term;
        cout << "请输入部分用户名进行模糊搜索（输入'*'查看所有）: ";
        getline(cin, search_term);

        vector<StudentRecord> searchResults;

        if (search_term == "*") {
            // 搜索所有学生
            for (const auto& student : students) {
                if (student.username != "admin") {
                    vector<StudentRecord> records = load_student_records(student.username);
                    searchResults.insert(searchResults.end(), records.begin(), records.end());
                }
            }
        }
        else {
            // 存储匹配的学生用户名
            vector<string> matched_usernames;

            // 转换为小写以进行不区分大小写的搜索
            string search_term_lower = search_term;
            transform(search_term_lower.begin(), search_term_lower.end(), search_term_lower.begin(), ::tolower);

            for (const auto& student : students) {
                if (student.username == "admin") continue; // 跳过admin用户

                string username_lower = student.username;
                transform(username_lower.begin(), username_lower.end(), username_lower.begin(), ::tolower);

                // 检查是否包含搜索词
                if (username_lower.find(search_term_lower) != string::npos) {
                    matched_usernames.push_back(student.username);
                }
            }

            if (matched_usernames.empty()) {
                print_error("未找到匹配的学生！");
                cout << "按任意键返回...";
                getchar();
                return;
            }
            else if (matched_usernames.size() == 1) {
                // 直接搜索唯一匹配的学生
                searchResults = load_student_records(matched_usernames[0]);
            }
            else {
                // 显示所有匹配的学生，让用户选择
                cout << "\n找到 " << matched_usernames.size() << " 个匹配的学生：" << endl;
                cout << "=================================" << endl;

                for (size_t i = 0; i < matched_usernames.size(); i++) {
                    cout << i + 1 << ". " << matched_usernames[i] << endl;
                }

                cout << "0. 取消搜索" << endl;
                cout << "=================================" << endl;
                cout << "请选择要查看的学生编号 (0-" << matched_usernames.size() << "): ";

                int select;
                cin >> select;
                cin.ignore();

                if (select > 0 && select <= static_cast<int>(matched_usernames.size())) {
                    searchResults = load_student_records(matched_usernames[select - 1]);
                }
                else {
                    cout << "搜索操作已取消。" << endl;
                    cout << "按任意键返回...";
                    getchar();
                    return;
                }
            }
        }

        if (searchResults.empty()) {
            print_warning("未找到相关成绩记录！");
            cout << "按任意键返回...";
            getchar();
            return;
        }

        // 显示搜索结果
        cout << "\n══════════════════ 搜索结果 ══════════════════" << endl;
        cout << left << setw(15) << "用户名"
            << setw(20) << "测试时间"
            << setw(10) << "章节"
            << setw(8) << "题数"
            << setw(8) << "正确"
            << setw(10) << "正确率" << endl;
        cout << string(81, '=') << endl;

        for (const auto& record : searchResults) {
            string displayTime = record.testTime;
            if (displayTime.length() > 19) displayTime = displayTime.substr(0, 19);

            string displayChapter = record.chapter;
            if (displayChapter.length() > 8) displayChapter = displayChapter.substr(0, 8) + "...";

            cout << left << setw(15) << record.username.substr(0, 14)
                << setw(20) << displayTime
                << setw(10) << displayChapter
                << setw(8) << record.totalQuestions
                << setw(8) << record.correctAnswers
                << setw(10) << fixed << setprecision(1) << record.accuracy << "%";

            if (record.accuracy >= 90) cc.printGreen(" ✓");
            else if (record.accuracy >= 70) cc.printYellow(" ✓");
            else if (record.accuracy >= 60) cout << " ○";
            else cc.printRed(" ✗");

            cout << endl;
        }

        cout << "\n共找到 " << searchResults.size() << " 条记录" << endl;
        cout << "按任意键返回...";
        getchar();

    }

}

// 3. 成绩统计分析
void analyze_student_scores() {
    print_header("成绩统计分析");

    // 收集所有成绩数据
    vector<double> allScores;
    map<string, vector<double>> chapterScores;
    map<string, int> userTestCount;

    for (const auto& student : students) {
        if (student.username != "admin") {
            vector<StudentRecord> records = load_student_records(student.username);
            userTestCount[student.username] = records.size();

            for (const auto& record : records) {
                allScores.push_back(record.accuracy);
                chapterScores[record.chapter].push_back(record.accuracy);
            }
        }
    }

    if (allScores.empty()) {
        print_warning("暂无成绩数据可分析！");
        cout << "按任意键返回...";
        getchar();
        return;
    }

    // 计算统计指标
    double totalScore = 0;
    double maxScore = 0;
    double minScore = 100;

    for (double score : allScores) {
        totalScore += score;
        if (score > maxScore) maxScore = score;
        if (score < minScore) minScore = score;
    }

    double avgScore = totalScore / allScores.size();

    // 计算标准差
    double variance = 0;
    for (double score : allScores) {
        variance += pow(score - avgScore, 2);
    }
    variance /= allScores.size();
    double stdDev = sqrt(variance);

    // 计算分数段分布
    vector<int> scoreRanges(6, 0); // 0-59, 60-69, 70-79, 80-89, 90-99, 100
    for (double score : allScores) {
        if (score < 60) scoreRanges[0]++;
        else if (score < 70) scoreRanges[1]++;
        else if (score < 80) scoreRanges[2]++;
        else if (score < 90) scoreRanges[3]++;
        else if (score < 100) scoreRanges[4]++;
        else scoreRanges[5]++;
    }

    // 显示统计分析结果
    cout << "\n══════════════════ 统计分析 ══════════════════" << endl;
    cout << "总测试次数: " << allScores.size() << " 次" << endl;
    cout << "参与学生数: " << userTestCount.size() << " 人" << endl;
    cout << "平均正确率: " << fixed << setprecision(2) << avgScore << "%" << endl;
    cout << "最高正确率: " << fixed << setprecision(2) << maxScore << "%" << endl;
    cout << "最低正确率: " << fixed << setprecision(2) << minScore << "%" << endl;
    cout << "标准差: " << fixed << setprecision(2) << stdDev << endl;

    //// 显示分数段分布
    //cout << "\n════════════════ 分数段分布 ════════════════" << endl;
    //vector<string> rangeLabels = { "0-59%", "60-69%", "70-79%", "80-89%", "90-99%", "100%" };
    //for (int i = 0; i < 6; i++) {
    //    double percentage = (double)scoreRanges[i] / allScores.size() * 100;
    //    cout << left << setw(10) << rangeLabels[i]
    //        << ": " << scoreRanges[i] << " 次 ("
    //        << fixed << setprecision(1) << percentage << "%) ";

    //    // 显示条形图
    //    int barLength = (int)(percentage / 2);
    //    cout << "[";
    //    for (int j = 0; j < barLength; j++) {
    //        if (i < 2) cc.printRed("█");
    //        else if (i < 4) cc.printYellow("█");
    //        else cc.printGreen("█");
    //    }
    //    for (int j = barLength; j < 50; j++) cout << " ";
    //    cout << "]" << endl;
    //}

        // 显示分数段分布
    cout << "\n════════════════ 分数段分布 ════════════════" << endl;
    vector<string> rangeLabels = { "0-59%", "60-69%", "70-79%", "80-89%", "90-99%", "100%" };
    for (int i = 0; i < 6; i++) {
        double percentage = (double)scoreRanges[i] / allScores.size() * 100;
        cout << left << setw(10) << rangeLabels[i]
            << ": " << scoreRanges[i] << " 次 ";

        // 显示条形图
        int barLength = (int)(percentage / 2);
        cout << "[";
        for (int j = 0; j < barLength; j++) {
            if (i < 2) cc.printRed("█");
            else if (i < 4) cc.printYellow("█");
            else cc.printGreen("█");
        }
        for (int j = barLength; j < 50; j++) cout << " ";
        cout << "](" << fixed << setprecision(1) << percentage << "%) " << endl;
    }

    // 显示章节统计
    cout << "\n════════════════ 章节分析 ════════════════" << endl;
    cout << left << setw(15) << "综合练习"
        << setw(8) << "测试数"
        << setw(10) << "平均分"
        << setw(10) << "通过率" << endl;
    cout << string(43, '=') << endl;

    for (const auto& chapter : chapterScores) {
        double chapterTotal = 0;
        int passCount = 0;

        for (double score : chapter.second) {
            chapterTotal += score;
            if (score >= 60) passCount++;
        }

        double chapterAvg = chapterTotal / chapter.second.size();
        double passRate = (double)passCount / chapter.second.size() * 100;

        string chapterName = chapter.first;
        if (chapterName.length() > 12) chapterName = chapterName.substr(0, 12) + "...";

        cout << left << setw(15) << chapterName
            << setw(8) << chapter.second.size()
            << setw(10) << fixed << setprecision(1) << chapterAvg << "%"
            << setw(10) << fixed << setprecision(1) << passRate << "%" << endl;
    }

    // 显示活跃学生
    cout << "\n════════════════ 学生活跃度 ════════════════" << endl;
    vector<pair<string, int>> sortedUsers(userTestCount.begin(), userTestCount.end());
    sort(sortedUsers.begin(), sortedUsers.end(),
        [](const pair<string, int>& a, const pair<string, int>& b) {
            return a.second > b.second;
        });

    int displayCount = min(10, (int)sortedUsers.size());
    for (int i = 0; i < displayCount; i++) {
        cout << left << setw(3) << (i + 1) << ". "
            << setw(15) << sortedUsers[i].first.substr(0, 14)
            << ": " << sortedUsers[i].second << " 次测试" << endl;
    }

    cout << "\n══════════════════════════════════════════════" << endl;
    cout << "\n按任意键返回...";
    getchar();
}

// 4. 导出成绩报表
void export_student_scores() {
    print_header("导出成绩报表");

    cout << "请选择导出格式：" << endl;
    cout << "1. 导出为CSV文件（可用Excel打开）" << endl;
    cout << "2. 导出为文本文件" << endl;
    cout << "0. 返回" << endl;
    cout << "请选择: ";

    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 0) return;

    string filename;
    cout << "请输入导出文件名（不含扩展名）: ";
    getline(cin, filename);

    if (choice == 1) {
        filename += ".csv";
        ofstream file(filename);

        if (!file) {
            print_error("无法创建文件！");
            cout << "按任意键返回...";
            getchar();
            return;
        }

        // 写入CSV头部
        file << "用户名,测试时间,章节,总题数,答对题数,正确率(%),错题数量\n";

        // 收集所有数据
        int recordCount = 0;
        for (const auto& student : students) {
            if (student.username != "admin") {
                vector<StudentRecord> records = load_student_records(student.username);
                for (const auto& record : records) {
                    file << record.username << ","
                        << record.testTime << ","
                        << record.chapter << ","
                        << record.totalQuestions << ","
                        << record.correctAnswers << ","
                        << fixed << setprecision(2) << record.accuracy << ","
                        << record.wrongQuestions.size() << "\n";
                    recordCount++;
                }
            }
        }

        file.close();
        print_success("成功导出 " + to_string(recordCount) + " 条记录到 " + filename);

    }
    else if (choice == 2) {
        filename += ".txt";
        ofstream file(filename);

        if (!file) {
            print_error("无法创建文件！");
            cout << "按任意键返回...";
            getchar();
            return;
        }

        // 写入文本格式
        file << "==========================================\n";
        file << "            学生成绩报表\n";
        file << "==========================================\n\n";

        int recordCount = 0;
        for (const auto& student : students) {
            if (student.username != "admin") {
                vector<StudentRecord> records = load_student_records(student.username);
                if (!records.empty()) {
                    file << "学生: " << student.username << "\n";
                    file << "测试次数: " << records.size() << "\n";

                    double totalAccuracy = 0;
                    for (const auto& record : records) {
                        totalAccuracy += record.accuracy;
                    }
                    double avgAccuracy = totalAccuracy / records.size();

                    file << "平均正确率: " << fixed << setprecision(2) << avgAccuracy << "%\n";
                    file << "--------------------------------------------------\n";

                    for (const auto& record : records) {
                        file << "测试时间: " << record.testTime << "\n";
                        file << "章节: " << record.chapter << "\n";
                        file << "成绩: " << record.correctAnswers << "/" << record.totalQuestions
                            << " (" << fixed << setprecision(2) << record.accuracy << "%)\n";
                        file << "错题: " << record.wrongQuestions.size() << " 题\n";
                        file << "--------------------------------------------------\n";
                        recordCount++;
                    }
                    file << "\n";
                }
            }
        }

        file.close();
        print_success("成功导出 " + to_string(recordCount) + " 条记录到 " + filename);
    }

    cout << "文件已保存到当前目录。" << endl;
    cout << "按任意键返回...";
    getchar();
}

// 辅助函数：加载学生成绩记录
vector<StudentRecord> load_student_records(const string& username) {
    vector<StudentRecord> records;
    string filename = "test_records_" + username + ".txt";
    ifstream file(filename);

    if (!file) {
        return records;
    }

    StudentRecord currentRecord;
    string line;
    int lineCount = 0;
    bool readingRecord = false;

    while (getline(file, line)) {
        if (line.find("测试时间: ") == 0) {
            if (readingRecord) {
                records.push_back(currentRecord);
                currentRecord = StudentRecord();
            }
            currentRecord.username = username;
            currentRecord.testTime = line.substr(8);
            readingRecord = true;
            lineCount = 1;
        }
        else if (line.find("章节: ") == 0 && readingRecord) {
            currentRecord.chapter = line.substr(5);
            lineCount = 2;
        }
        else if (line.find("总题数: ") == 0 && readingRecord) {
            currentRecord.totalQuestions = stoi(line.substr(7));
            lineCount = 3;
        }
        else if (line.find("答对题数: ") == 0 && readingRecord) {
            currentRecord.correctAnswers = stoi(line.substr(10));
            lineCount = 4;
        }
        else if (line.find("正确率: ") == 0 && readingRecord) {
            string accStr = line.substr(7);
            accStr = accStr.substr(0, accStr.find("%"));
            currentRecord.accuracy = stod(accStr);
            lineCount = 5;
        }
        else if (line.find("错题ID: ") == 0 && readingRecord) {
            string idsStr = line.substr(7);
            stringstream ss(idsStr);
            string id;
            while (getline(ss, id, ',')) {
                // 清理空格
                id.erase(remove_if(id.begin(), id.end(), ::isspace), id.end());
                if (!id.empty()) {
                    currentRecord.wrongQuestions.push_back(id);
                }
            }
            lineCount = 6;
        }
        else if (line.find("--------------------------------") != string::npos && readingRecord) {
            records.push_back(currentRecord);
            currentRecord = StudentRecord();
            readingRecord = false;
        }
    }

    // 处理最后一个记录
    if (readingRecord) {
        records.push_back(currentRecord);
    }

    file.close();
    return records;
}
// 题库模块管理
void manage_question_bank() {
    int choice;

    do {
        menuKey_Bank();
        cout << "请选择 (0-5): ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            view_questions();
            break;
        case 2:
            insert_question();
            break;
        case 3:
            batch_insert_questions();  // 新增批量插入功能
            break;
        case 4:
            delete_question();
            break;
        case 5:
            modify_question();
            break;
        case 0:
            return;
        default:
            cout << "无效选择，请重新输入！" << endl;
            cout << "按任意键继续...";
            getchar();
            break;
        }
    } while (true);
}

// 插入学生信息
void insert_student_info() {
    cout << "\033c";
    cout << "\n========== 插入学生信息 ==========" << endl;

    string username, password;

    cout << "请输入用户名: ";
    getline(cin, username);

    cout << "请输入密码: ";
    getline(cin, password);

    if (validate_username(username) && validate_password(password)) {
        if (!check_student_exists(students, username)) {
            add_student(students, username, password);
            save_students(students);
            cout << "学生信息插入成功！" << endl;
        }
        else {
            cout << "用户名已存在！" << endl;
        }
    }
    else {
        cout << "用户名或密码格式不正确！" << endl;
    }

    cout << "按任意键继续...";
    getchar();
}

// 删除学生信息

void delete_student_info() {
    cout << "\033c";
    cout << "\n========== 删除学生信息 ==========" << endl;


    int search_choice;
    cout << "请选择搜索方式：" << endl;
    cout << "1. 精确搜索（输入完整用户名）" << endl;
    cout << "2. 模糊搜索（输入部分用户名）" << endl;
    cout << "0. 返回" << endl;
    cout << "请选择 (0-2): ";
    cin >> search_choice;
    cin.ignore();

    if (search_choice == 0) return;

    if (search_choice == 1) {//精确搜索
        string username;
        cout << "请输入要删除的用户名（输0返回）: ";
        getline(cin, username);
        if (username == "0") return;

        bool found = false;
        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->username == username) {
                students.erase(it);
                save_students(students);
                cout << "学生信息删除成功！" << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "未找到该学生！" << endl;
        }
    }
    if (search_choice == 2) {//模糊搜索
        string search_term;
        cout << "请输入部分用户名进行模糊搜索（输0返回）: ";
        getline(cin, search_term);
        if (search_term == "0") return;

        // 存储匹配的学生索引
        vector<int> matched_indices;

        // 转换为小写以进行不区分大小写的搜索
        string search_term_lower = search_term;
        transform(search_term_lower.begin(), search_term_lower.end(), search_term_lower.begin(), ::tolower);

        for (size_t i = 0; i < students.size(); i++) {
            string username_lower = students[i].username;
            transform(username_lower.begin(), username_lower.end(), username_lower.begin(), ::tolower);

            // 检查是否包含搜索词
            if (username_lower.find(search_term_lower) != string::npos) {
                matched_indices.push_back(i);
            }
        }

        if (matched_indices.empty()) {
            cout << "未找到匹配的学生！" << endl;
        }
        else {
            // 显示所有匹配的学生，让用户选择
            cout << "\n找到 " << matched_indices.size() << " 个匹配的学生：" << endl;
            cout << "=================================" << endl;

            for (size_t i = 0; i < matched_indices.size(); i++) {
                int index = matched_indices[i];
                cout << i + 1 << ". " << students[index].username << endl;
            }

            cout << "0. 取消删除" << endl;
            cout << "=================================" << endl;
            cout << "请选择要删除的学生编号 (0-" << matched_indices.size() << "): ";

            int select;
            cin >> select;
            cin.ignore();

            if (select > 0 && select <= static_cast<int>(matched_indices.size())) {
                int index = matched_indices[select - 1];
                cout << "\n确定要删除学生 '" << students[index].username << "' 吗？(y/n): ";
                char confirm;
                cin >> confirm;
                cin.ignore();

                if (confirm == 'y' || confirm == 'Y') {
                    students.erase(students.begin() + index);
                    save_students(students);
                    cout << "学生信息删除成功！" << endl;
                }
                else {
                    cout << "删除操作已取消。" << endl;
                }
            }
            else {
                cout << "删除操作已取消。" << endl;
            }
        }

    }

    cout << "按任意键继续...";
    getchar();
}


// 修改学生信息
void modify_student_info() {
    cout << "\033c";
    cout << "\n========== 修改学生信息 ==========" << endl;

    int search_choice;
    cout << "请选择搜索方式：" << endl;
    cout << "1. 精确搜索（输入完整用户名）" << endl;
    cout << "2. 模糊搜索（输入部分用户名）" << endl;
    cout << "0. 返回" << endl;
    cout << "请选择 (0-2): ";
    cin >> search_choice;
    cin.ignore();

    if (search_choice == 0) return;

    if (search_choice == 1) {//精确搜索

        string username, new_password;
        cout << "请输入要修改的用户名（输0返回）: ";
        getline(cin, username);
        if (username == "0") return;

        bool found = false;
        for (auto& student : students) {
            if (student.username == username) {
                cout << "请输入新密码: ";
                getline(cin, new_password);

                if (validate_password(new_password)) {
                    student.password = new_password;
                    save_students(students);
                    cout << "学生信息修改成功！" << endl;
                }
                else {
                    cout << "密码格式不正确！" << endl;
                }
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "未找到该学生！" << endl;
        }
    }

    if (search_choice == 2) {//模糊搜索
        string search_term;
        cout << "请输入部分用户名进行模糊搜索（输0返回）: ";
        getline(cin, search_term);
        if (search_term == "0") return;

        // 存储匹配的学生索引
        vector<int> matched_indices;

        // 转换为小写以进行不区分大小写的搜索
        string search_term_lower = search_term;
        transform(search_term_lower.begin(), search_term_lower.end(), search_term_lower.begin(), ::tolower);

        for (size_t i = 0; i < students.size(); i++) {
            string username_lower = students[i].username;
            transform(username_lower.begin(), username_lower.end(), username_lower.begin(), ::tolower);

            // 检查是否包含搜索词
            if (username_lower.find(search_term_lower) != string::npos) {
                matched_indices.push_back(i);
            }
        }

        if (matched_indices.empty()) {
            cout << "未找到匹配的学生！" << endl;
        }
        else {
            // 显示所有匹配的学生，让用户选择
            cout << "\n找到 " << matched_indices.size() << " 个匹配的学生：" << endl;
            cout << "=================================" << endl;

            for (size_t i = 0; i < matched_indices.size(); i++) {
                int index = matched_indices[i];
                cout << i + 1 << ". " << students[index].username << endl;
            }

            cout << "0. 取消修改" << endl;
            cout << "=================================" << endl;
            cout << "请选择要修改的学生编号 (0-" << matched_indices.size() << "): ";

            int select;
            cin >> select;
            cin.ignore();

            if (select > 0 && select <= static_cast<int>(matched_indices.size())) {
                int index = matched_indices[select - 1];
                cout << "找到学生: " << students[index].username << endl;

                string new_password, confirm_password;
                cout << "请输入新密码: ";
                getline(cin, new_password);

                if (validate_password(new_password)) {
                    cout << "请确认新密码: ";
                    getline(cin, confirm_password);

                    if (new_password == confirm_password) {
                        students[index].password = new_password;
                        save_students(students);
                        cout << "学生信息修改成功！" << endl;
                    }
                    else {
                        cout << "两次输入的密码不一致！" << endl;
                    }
                }
                else {
                    cout << "密码格式不正确！" << endl;
                }
            }
            else {
                cout << "修改操作已取消。" << endl;
            }
        }


    }

    cout << "按任意键继续...";
    getchar();
}
// 查看题目信息
void view_questions() {
    cout << "\033c";
    print_header("查看题目信息");

    vector<string> filenames = { "TiKu_1.txt", "TiKu_2.txt", "TiKu_3.txt" };
    vector<string> chapterNames = { "第一章题库 - 基础语法", "第二章题库 - 流程控制", "第三章题库 - 数组与字符串" };

    for (size_t i = 0; i < filenames.size(); i++) {
        vector<Question> questions = readQuestionsFromFile(filenames[i]);
        if (!questions.empty()) {
            cout << "\n" << chapterNames[i] << " (共 " << questions.size() << " 题)" << endl;
            print_line('-', 60);

            for (size_t j = 0; j < questions.size(); j++) {
                const auto& q = questions[j];
                cout << "\n题目编号: " << (j + 1) << endl;
                cout << "题目ID: " << q.id << endl;
                cout << "内容: " << q.content << endl;
                cout << "选项A: " << q.optionA << endl;
                cout << "选项B: " << q.optionB << endl;
                cout << "选项C: " << q.optionC << endl;
                cout << "选项D: " << q.optionD << endl;
                cout << "正确答案: " << q.answer << endl;
                cout << "难度: " << q.difficulty << "/5" << endl;
                cout << "重要性: " << q.importance << "/5" << endl;
                cout << "------------------------------" << endl;
            }
        }
    }

    cout << "\n按任意键继续...";
    getchar();
}

// 插入题目功能
void insert_question() {
    cout << "\033c";
    cout << "\n========== 插入题目 ==========" << endl;

    // 选择题库
    cout << "请选择要插入题目的题库：" << endl;
    cout << "1. 第一章题库 (TiKu_1.txt)" << endl;
    cout << "2. 第二章题库 (TiKu_2.txt)" << endl;
    cout << "3. 第三章题库 (TiKu_3.txt)" << endl;
    cout << "请选择 (1-3): ";

    int bankChoice;
    cin >> bankChoice;
    cin.ignore();

    string filename;
    switch (bankChoice) {
    case 1: filename = "TiKu_1.txt"; break;
    case 2: filename = "TiKu_2.txt"; break;
    case 3: filename = "TiKu_3.txt"; break;
    default:
        cout << "无效选择！" << endl;
        cout << "按任意键继续...";
        getchar();
        return;
    }

    // 读取现有题目
    vector<Question> questions = readQuestionsFromFile(filename);

    // 输入新题目信息
    Question newQuestion;

    //cout << "\n请输入题目信息：" << endl;
   // cout << "----------------------------" << endl;

    // 输入题目ID
    int currentIdMax = questions.size() - 1;  // 修改这里
    if (currentIdMax >= 0) {  // 添加安全检查
        newQuestion.id = to_string(stoi(questions[currentIdMax].id) + 1);
    }
    else {
        newQuestion.id = "1001";  // 如果是第一个题目，使用默认ID
    }



    cout << "题目ID : " << newQuestion.id << endl;
    // getline(cin, newQuestion.id);

     // 检查ID是否重复
    /* for (const auto& q : questions) {
         if (q.id == newQuestion.id) {
             cout << "错误：题目ID已存在！" << endl;
             cout << "按任意键继续...";
             getchar();
             return;
         }
     }*/

     // 输入题目内容
    cout << "题目内容: ";
    getline(cin, newQuestion.content);

    // 输入选项
    cout << "选项A: ";
    getline(cin, newQuestion.optionA);
    newQuestion.optionA = "A. " + newQuestion.optionA;
    cout << "选项B: ";
    getline(cin, newQuestion.optionB);
    newQuestion.optionB = "B. " + newQuestion.optionB;
    cout << "选项C: ";
    getline(cin, newQuestion.optionC);
    newQuestion.optionC = "C. " + newQuestion.optionC;
    cout << "选项D: ";
    getline(cin, newQuestion.optionD);
    newQuestion.optionD = "D. " + newQuestion.optionD;
    // 输入正确答案
    string answer;
    while (true) {
        cout << "正确答案 (A/B/C/D): ";
        getline(cin, answer);

        // 转换为大写并验证
        for (char& c : answer) {
            c = toupper(c);
        }

        if (answer == "A" || answer == "B" || answer == "C" || answer == "D") {
            newQuestion.answer = answer;
            break;
        }
        else {
            cout << "错误：答案必须是A、B、C或D中的一个！" << endl;
        }
    }
    //cout << "请输入题目的难度 (1-5): ";
    //cin >> newQuestion.difficulty;
    int difficulty;
    while (true) {
        cout << "请输入题目的难度 (1-5): ";
        cin >> difficulty;

        if (difficulty == 1 || difficulty == 2 || difficulty == 3 || difficulty == 4 || difficulty == 5) {
            newQuestion.difficulty = difficulty;
            break;
        }
        else {
            cout << "错误：难度必须在（1-5）范围内！" << endl;
        }
    }

    // 确认信息
    cout << "\n请确认题目信息：" << endl;
    cout << "==============================" << endl;
    cout << "题目ID: " << newQuestion.id << endl;

    cout << "题目内容: " << newQuestion.content << endl;
    cout << "选项A: " << newQuestion.optionA << endl;
    cout << "选项B: " << newQuestion.optionB << endl;
    cout << "选项C: " << newQuestion.optionC << endl;
    cout << "选项D: " << newQuestion.optionD << endl;
    cout << "正确答案: " << newQuestion.answer << endl;
    cout << "难度: " << newQuestion.difficulty << endl;
    cout << "==============================" << endl;

    cout << "是否确认添加？(y/n): ";
    // 清空输入缓冲区
    cin.clear();
    cin.ignore(1000, '\n');  // 忽略最多1000个字符，直到遇到换行符


    // 然后再获取用户输入
    string confirm = "";
    cout << "是否确认添加题目？(y/n): ";
    getline(cin, confirm);


    if (confirm == "y" || confirm == "Y") {
        // 添加到题目列表
        questions.push_back(newQuestion);

        // 保存到文件
        if (saveQuestionsToFile(filename, questions)) {
            cout << "题目添加成功！" << endl;
            cout << "新题目已保存到 " << filename << endl;
        }
        else {
            cout << "错误：保存题目失败！" << endl;
        }
    }
    else {
        cout << "已取消添加题目。" << endl;
    }

    cout << "按任意键继续...";
    cin.get();  // 更安全的方式

}

// 保存题目到文件的辅助函数（需要添加到函数声明中）
bool saveQuestionsToFile(const string& filename, const vector<Question>& questions) {
    ofstream file(filename);

    if (!file) {
        cerr << "无法打开文件: " << filename << endl;
        return false;
    }

    for (const auto& q : questions) {
        file << q.id << endl;
        file << q.content << endl;
        file << q.optionA << endl;
        file << q.optionB << endl;
        file << q.optionC << endl;
        file << q.optionD << endl;
        file << q.answer << endl;
        file << q.difficulty << endl;
        file << endl;  // 题目之间空一行
    }

    file.close();
    return true;
}

// 批量插入题目
void batch_insert_questions() {
    cout << "\033c";
    cout << "\n========== 批量插入题目 ==========" << endl;

    // 选择题库
    cout << "请选择要插入题目的题库：" << endl;
    cout << "1. 第一章题库 (TiKu_1.txt)" << endl;
    cout << "2. 第二章题库 (TiKu_2.txt)" << endl;
    cout << "3. 第三章题库 (TiKu_3.txt)" << endl;
    cout << "请选择 (1-3): ";

    int bankChoice;
    cin >> bankChoice;
    cin.ignore();

    string filename;
    switch (bankChoice) {
    case 1: filename = "TiKu_1.txt"; break;
    case 2: filename = "TiKu_2.txt"; break;
    case 3: filename = "TiKu_3.txt"; break;
    default:
        cout << "无效选择！" << endl;
        cout << "按任意键继续...";
        getchar();
        return;
    }

    // 读取现有题目
    vector<Question> questions = readQuestionsFromFile(filename);

    cout << "\n批量插入题目模式（输入'quit'结束输入）" << endl;
    cout << "==================================" << endl;

    int count = 0;
    while (true) {
        Question newQuestion;

        cout << "\n第 " << (count + 1) << " 题：" << endl;
        int currentIdMax = questions.size() - 1;
        if (currentIdMax >= 0) {
            newQuestion.id = to_string(stoi(questions[currentIdMax].id) + 1);
        }
        else {
            newQuestion.id = "1001";
        }

        // 检查ID是否重复
        bool idExists = false;
        for (const auto& q : questions) {
            if (q.id == newQuestion.id) {
                cout << "错误：题目ID " << newQuestion.id << " 已存在，跳过此题！" << endl;
                idExists = true;
                break;
            }
        }

        if (idExists) {
            continue;
        }

        cout << "题目内容: (按quit结束)";
        getline(cin, newQuestion.content);

        if (newQuestion.content == "quit") {
            break;
        }
        cout << "选项A: (按quit结束)";
        getline(cin, newQuestion.optionA);
        if (newQuestion.optionA == "quit") {
            break;
        }
        newQuestion.optionA = "A. " + newQuestion.optionA;
        cout << "选项B: (按quit结束) ";
        getline(cin, newQuestion.optionB);
        if (newQuestion.optionB == "quit") {
            break;
        }
        newQuestion.optionB = "B. " + newQuestion.optionB;
        cout << "选项C: (按quit结束)";
        getline(cin, newQuestion.optionC);
        if (newQuestion.optionC == "quit") {
            break;
        }
        newQuestion.optionC = "C. " + newQuestion.optionC;
        cout << "选项D: (按quit结束)";
        getline(cin, newQuestion.optionD);
        if (newQuestion.optionD == "quit") {
            break;
        }
        newQuestion.optionD = "D. " + newQuestion.optionD;

        // 输入正确答案
        string answer;
        while (true) {
            cout << "正确答案 (A/B/C/D): ";
            getline(cin, answer);

            for (char& c : answer) {
                c = toupper(c);
            }

            if (answer == "A" || answer == "B" || answer == "C" || answer == "D") {
                newQuestion.answer = answer;
                break;
            }
            else {
                cout << "错误：答案必须是A、B、C或D中的一个！" << endl;
            }
        }

        // 输入难度
        bool isValidDifficulty = false;
        while (!isValidDifficulty) {
            cout << "难度 (1-5): ";
            string difficultyInput;
            getline(cin, difficultyInput);

            // 检查是否要退出
            if (difficultyInput == "quit") {
                return;
            }


            int difficulty = stoi(difficultyInput);
            if (difficulty >= 1 && difficulty <= 5) {
                newQuestion.difficulty = difficulty;

                isValidDifficulty = true;
            }
            else {
                cout << "难度必须在1-5之间！" << endl;
                continue; // 跳过当前题目的添加
            }


        }

        // 添加到列表
        questions.push_back(newQuestion);
        count++;
        cout << "题目添加成功！" << endl;
    }

    if (count > 0) {
        // 保存到文件
        if (saveQuestionsToFile(filename, questions)) {
            cout << "\n批量插入完成！" << endl;
            cout << "成功添加 " << count << " 道题目到 " << filename << endl;
        }
        else {
            cout << "错误：保存题目失败！" << endl;
        }
    }
    else {
        cout << "未添加任何题目。" << endl;
    }

    cout << "按任意键继续...";
    getchar();
}

// 删除题目功能
void delete_question() {
    cout << "\033c";
    cout << "\n========== 删除题目 ==========" << endl;

    // 选择题库
    cout << "请选择要删除题目的题库：" << endl;
    cout << "1. 第一章题库 (TiKu_1.txt)" << endl;
    cout << "2. 第二章题库 (TiKu_2.txt)" << endl;
    cout << "3. 第三章题库 (TiKu_3.txt)" << endl;
    cout << "请选择 (1-3): ";

    int bankChoice;
    cin >> bankChoice;
    cin.ignore();

    string filename;
    switch (bankChoice) {
    case 1: filename = "TiKu_1.txt"; break;
    case 2: filename = "TiKu_2.txt"; break;
    case 3: filename = "TiKu_3.txt"; break;
    default:
        cout << "无效选择！" << endl;
        cout << "按任意键继续...";
        getchar();
        return;
    }

    // 读取现有题目
    vector<Question> questions = readQuestionsFromFile(filename);
    if (questions.empty()) {
        cout << "题库为空，无法删除题目！" << endl;
        cout << "按任意键继续...";
        getchar();
        return;
    }

    cout << "\n当前题库共有 " << questions.size() << " 道题目" << endl;

    // 显示题目列表
    cout << "\n题目列表：" << endl;
    cout << "==========================================" << endl;
    for (size_t i = 0; i < questions.size(); i++) {
        cout << "[" << i + 1 << "] ID: " << questions[i].id
            << " - " << (questions[i].content.length() > 40 ?
                questions[i].content.substr(0, 40) + "..." : questions[i].content) << endl;
    }
    cout << "==========================================" << endl;

    // 选择删除方式
    cout << "\n请选择删除方式：" << endl;
    cout << "1. 按题目ID删除" << endl;
    cout << "2. 按题目序号删除" << endl;
    cout << "3. 批量删除题目" << endl;
    cout << "4. 按关键词搜索删除" << endl;
    cout << "0. 返回上级菜单" << endl;
    cout << "请选择 (0-4): ";

    int deleteChoice;
    cin >> deleteChoice;
    cin.ignore();

    switch (deleteChoice) {
    case 1:
        delete_question_by_id(questions, filename);
        break;
    case 2:
        delete_question_by_index(questions, filename);
        break;
    case 3:
        batch_delete_questions(questions, filename);
        break;
    case 4:
        search_and_delete_questions(questions, filename);
        break;
    case 0:
        cout << "返回上级菜单..." << endl;
        return;
    default:
        cout << "无效选择！" << endl;
        break;
    }

    cout << "按任意键继续...";
    getchar();
}

// 按题目ID删除
void delete_question_by_id(vector<Question>& questions, const string& filename) {
    cout << "\n========== 按ID删除题目 ==========" << endl;

    string targetId;
    cout << "请输入要删除的题目ID: ";
    getline(cin, targetId);

    // 查找题目
    auto it = questions.begin();
    bool found = false;

    while (it != questions.end()) {
        if (it->id == targetId) {
            // 显示题目详情
            cout << "\n找到题目：" << endl;
            cout << "题目ID: " << it->id << endl;
            cout << "题目内容: " << it->content << endl;
            cout << "选项A: " << it->optionA << endl;
            cout << "选项B: " << it->optionB << endl;
            cout << "选项C: " << it->optionC << endl;
            cout << "选项D: " << it->optionD << endl;
            cout << "正确答案: " << it->answer << endl;
            cout << "难度: " << it->difficulty << endl;

            // 确认删除
            cout << "\n确认删除这道题目吗？(y/n): ";
            string confirm;
            getline(cin, confirm);

            if (confirm == "y" || confirm == "Y") {
                it = questions.erase(it);
                if (saveQuestionsToFile(filename, questions)) {
                    cout << "✅ 题目删除成功！" << endl;
                    cout << "删除后题库剩余 " << questions.size() << " 道题目" << endl;
                }
                else {
                    cout << "❌ 保存失败！" << endl;
                }
            }
            else {
                cout << "取消删除。" << endl;
            }
            found = true;
            break;
        }
        else {
            it++;
        }
    }

    if (!found) {
        cout << "❌ 未找到ID为 " << targetId << " 的题目！" << endl;
    }
}

// 按题目序号删除
void delete_question_by_index(vector<Question>& questions, const string& filename) {
    cout << "\n========== 按序号删除题目 ==========" << endl;

    int index;
    cout << "请输入要删除的题目序号 (1-" << questions.size() << "): ";
    cin >> index;
    cin.ignore();

    if (index < 1 || index > static_cast<int>(questions.size())) {
        cout << "❌ 序号无效！" << endl;
        return;
    }

    // 显示题目详情
    Question& targetQuestion = questions[index - 1];
    cout << "\n题目详情：" << endl;
    cout << "题目ID: " << targetQuestion.id << endl;
    cout << "题目内容: " << targetQuestion.content << endl;
    cout << "选项A: " << targetQuestion.optionA << endl;
    cout << "选项B: " << targetQuestion.optionB << endl;
    cout << "选项C: " << targetQuestion.optionC << endl;
    cout << "选项D: " << targetQuestion.optionD << endl;
    cout << "正确答案: " << targetQuestion.answer << endl;
    cout << "难度: " << targetQuestion.difficulty << endl;

    // 确认删除
    cout << "\n确认删除这道题目吗？(y/n): ";
    string confirm;
    getline(cin, confirm);

    if (confirm == "y" || confirm == "Y") {
        questions.erase(questions.begin() + index - 1);
        if (saveQuestionsToFile(filename, questions)) {
            cout << "✅ 题目删除成功！" << endl;
            cout << "删除后题库剩余 " << questions.size() << " 道题目" << endl;
        }
        else {
            cout << "❌ 保存失败！" << endl;
        }
    }
    else {
        cout << "取消删除。" << endl;
    }
}

// 批量删除题目
void batch_delete_questions(vector<Question>& questions, const string& filename) {
    cout << "\n========== 批量删除题目 ==========" << endl;
    cout << "请输入要删除的题目序号，用逗号或空格分隔 (例如: 1,3,5 或 1 3 5)" << endl;
    cout << "输入完成后按回车: ";

    string input;
    getline(cin, input);

    // 解析输入
    vector<int> indicesToDelete;
    stringstream ss(input);
    string token;

    while (getline(ss, token, ',')) {
        stringstream tokenStream(token);
        int num;
        while (tokenStream >> num) {
            if (num > 0 && num <= static_cast<int>(questions.size())) {
                indicesToDelete.push_back(num);
            }
        }
    }

    // 去重并排序
    sort(indicesToDelete.begin(), indicesToDelete.end());
    indicesToDelete.erase(unique(indicesToDelete.begin(), indicesToDelete.end()), indicesToDelete.end());

    if (indicesToDelete.empty()) {
        cout << "未输入有效序号！" << endl;
        return;
    }

    // 显示要删除的题目
    cout << "\n将要删除以下题目：" << endl;
    cout << "==========================================" << endl;
    for (int index : indicesToDelete) {
        cout << "[" << index << "] ID: " << questions[index - 1].id << " - "
            << (questions[index - 1].content.length() > 30 ?
                questions[index - 1].content.substr(0, 30) + "..." : questions[index - 1].content) << endl;
    }
    cout << "==========================================" << endl;

    // 确认删除
    cout << "\n确认删除这 " << indicesToDelete.size() << " 道题目吗？(y/n): ";
    string confirm;
    getline(cin, confirm);

    if (confirm == "y" || confirm == "Y") {
        // 从后往前删除，避免索引变化
        sort(indicesToDelete.rbegin(), indicesToDelete.rend());
        int deletedCount = 0;

        for (int index : indicesToDelete) {
            if (index >= 1 && index <= static_cast<int>(questions.size())) {
                questions.erase(questions.begin() + index - 1);
                deletedCount++;
            }
        }

        if (saveQuestionsToFile(filename, questions)) {
            cout << "✅ 成功删除 " << deletedCount << " 道题目！" << endl;
            cout << "删除后题库剩余 " << questions.size() << " 道题目" << endl;
        }
        else {
            cout << "❌ 保存失败！" << endl;
        }
    }
    else {
        cout << "取消批量删除。" << endl;
    }
}

// 按关键词搜索删除
void search_and_delete_questions(vector<Question>& questions, const string& filename) {
    cout << "\n========== 搜索删除题目 ==========" << endl;
    cout << "请输入搜索关键词（支持题目内容、选项内容搜索）: ";
    string keyword;
    getline(cin, keyword);

    vector<int> searchResults;

    // 搜索题目
    for (size_t i = 0; i < questions.size(); i++) {
        const Question& q = questions[i];

        // 检查关键词是否出现在题目内容或选项中
        if (q.content.find(keyword) != string::npos ||
            q.optionA.find(keyword) != string::npos ||
            q.optionB.find(keyword) != string::npos ||
            q.optionC.find(keyword) != string::npos ||
            q.optionD.find(keyword) != string::npos) {
            searchResults.push_back(i + 1);
        }
    }

    if (searchResults.empty()) {
        cout << "❌ 未找到包含关键词 '" << keyword << "' 的题目！" << endl;
        return;
    }

    // 显示搜索结果
    cout << "\n找到 " << searchResults.size() << " 道相关题目：" << endl;
    cout << "==========================================" << endl;
    for (int index : searchResults) {
        const Question& q = questions[index - 1];
        cout << "[" << index << "] ID: " << q.id << endl;
        cout << "    题目: " << (q.content.length() > 50 ? q.content.substr(0, 50) + "..." : q.content) << endl;
        cout << "    答案: " << q.answer << endl;
        cout << "    -------------------------" << endl;
    }

    // 选择删除方式
    cout << "\n请选择操作：" << endl;
    cout << "1. 删除所有搜索结果的题目" << endl;
    cout << "2. 选择删除部分题目" << endl;
    cout << "0. 返回" << endl;
    cout << "请选择 (0-2): ";

    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        // 删除所有搜索结果
        cout << "\n确认删除所有 " << searchResults.size() << " 道题目吗？(y/n): ";
        string confirm;
        getline(cin, confirm);

        if (confirm == "y" || confirm == "Y") {
            // 从后往前删除
            sort(searchResults.rbegin(), searchResults.rend());
            int deletedCount = 0;
            for (int index : searchResults) {
                questions.erase(questions.begin() + index - 1);
                deletedCount++;
            }

            if (saveQuestionsToFile(filename, questions)) {
                cout << "✅ 成功删除 " << deletedCount << " 道题目！" << endl;
                cout << "删除后题库剩余 " << questions.size() << " 道题目" << endl;
            }
        }
    }
    else if (choice == 2) {
        // 选择删除部分题目
        cout << "请输入要删除的题目序号，用逗号分隔: ";
        string input;
        getline(cin, input);

        vector<int> indicesToDelete;
        stringstream ss(input);
        string token;

        while (getline(ss, token, ',')) {
            int num = stoi(token);
            if (find(searchResults.begin(), searchResults.end(), num) != searchResults.end()) {
                indicesToDelete.push_back(num);
            }
        }

        if (!indicesToDelete.empty()) {
            // 从后往前删除
            sort(indicesToDelete.rbegin(), indicesToDelete.rend());
            int deletedCount = 0;

            for (int index : indicesToDelete) {
                questions.erase(questions.begin() + index - 1);
                deletedCount++;
            }

            if (saveQuestionsToFile(filename, questions)) {
                cout << "✅ 成功删除 " << deletedCount << " 道题目！" << endl;
                cout << "删除后题库剩余 " << questions.size() << " 道题目" << endl;
            }
        }
        else {
            cout << "未选择有效题目！" << endl;
        }
    }
}

// 修改题目功能
void modify_question() {
    cout << "\033c";
    cout << "\n========== 修改题目 ==========" << endl;

    // 选择题库
    cout << "请选择要修改题目的题库：" << endl;
    cout << "1. 第一章题库 (TiKu_1.txt)" << endl;
    cout << "2. 第二章题库 (TiKu_2.txt)" << endl;
    cout << "3. 第三章题库 (TiKu_3.txt)" << endl;
    cout << "请选择 (1-3): ";

    int bankChoice;
    cin >> bankChoice;
    cin.ignore();

    string filename;
    switch (bankChoice) {
    case 1: filename = "TiKu_1.txt"; break;
    case 2: filename = "TiKu_2.txt"; break;
    case 3: filename = "TiKu_3.txt"; break;
    default:
        cout << "无效选择！" << endl;
        cout << "按任意键继续...";
        getchar();
        return;
    }

    // 读取现有题目
    vector<Question> questions = readQuestionsFromFile(filename);
    if (questions.empty()) {
        cout << "题库为空，无法修改题目！" << endl;
        cout << "按任意键继续...";
        getchar();
        return;
    }

    cout << "\n当前题库共有 " << questions.size() << " 道题目" << endl;

    // 显示题目列表
    cout << "\n题目列表：" << endl;
    cout << "==========================================" << endl;
    for (size_t i = 0; i < questions.size(); i++) {
        cout << "[" << i + 1 << "] ID: " << questions[i].id
            << " - " << (questions[i].content.length() > 40 ?
                questions[i].content.substr(0, 40) + "..." : questions[i].content) << endl;
    }
    cout << "==========================================" << endl;

    // 选择修改方式
    cout << "\n请选择修改方式：" << endl;
    cout << "1. 按题目ID修改" << endl;
    cout << "2. 按题目序号修改" << endl;
    cout << "0. 返回上级菜单" << endl;
    cout << "请选择 (0-2): ";

    int modifyChoice;
    cin >> modifyChoice;
    cin.ignore();

    switch (modifyChoice) {
    case 1:
        modify_question_by_id(questions, filename);
        break;
    case 2:
        modify_question_by_index(questions, filename);
        break;
    case 0:
        cout << "返回上级菜单..." << endl;
        return;
    default:
        cout << "无效选择！" << endl;
        break;
    }

    cout << "按任意键继续...";
    getchar();
}

// 按题目ID修改
void modify_question_by_id(vector<Question>& questions, const string& filename) {
    cout << "\n========== 按ID修改题目 ==========" << endl;

    string targetId;
    cout << "请输入要修改的题目ID: ";
    getline(cin, targetId);

    // 查找题目
    bool found = false;
    for (auto& q : questions) {
        if (q.id == targetId) {
            found = true;
            // 显示原题目信息
            cout << "\n找到题目，原题目信息：" << endl;
            cout << "==============================" << endl;
            cout << "题目ID: " << q.id << endl;
            cout << "题目内容: " << q.content << endl;
            cout << "选项A: " << q.optionA << endl;
            cout << "选项B: " << q.optionB << endl;
            cout << "选项C: " << q.optionC << endl;
            cout << "选项D: " << q.optionD << endl;
            cout << "正确答案: " << q.answer << endl;
            cout << "难度" << q.difficulty << endl;
            cout << "==============================" << endl;

            // 修改题目
            modify_single_question(q, filename, questions);
            break;
        }
    }

    if (!found) {
        cout << "❌ 未找到ID为 " << targetId << " 的题目！" << endl;
    }
}

// 按题目序号修改
void modify_question_by_index(vector<Question>& questions, const string& filename) {
    cout << "\n========== 按序号修改题目 ==========" << endl;

    int index;
    cout << "请输入要修改的题目序号 (1-" << questions.size() << "): ";
    cin >> index;
    cin.ignore();

    if (index < 1 || index > static_cast<int>(questions.size())) {
        cout << "❌ 序号无效！" << endl;
        return;
    }

    // 显示原题目信息
    Question& q = questions[index - 1];
    cout << "\n原题目信息：" << endl;
    cout << "==============================" << endl;
    cout << "题目ID: " << q.id << endl;
    cout << "题目内容: " << q.content << endl;
    cout << "选项A: " << q.optionA << endl;
    cout << "选项B: " << q.optionB << endl;
    cout << "选项C: " << q.optionC << endl;
    cout << "选项D: " << q.optionD << endl;
    cout << "正确答案: " << q.answer << endl;
    cout << "==============================" << endl;

    // 修改题目
    modify_single_question(q, filename, questions);
}

// 修改单个题目
void modify_single_question(Question& question, const string& filename, vector<Question>& questions) {
    cout << "\n========== 修改题目内容 ==========" << endl;
    cout << "提示：直接回车表示保持原内容不变" << endl << endl;

    // 修改题目内容
    cout << "题目内容 [" << question.content << "]: ";
    string newContent;
    getline(cin, newContent);
    if (!newContent.empty()) {
        question.content = newContent;
    }

    // 修改选项 - 显示当前值，不需要用户重复输入完整选项名
    cout << "\n修改选项：" << endl;

    cout << "选项A [" << question.optionA << "]: ";
    string input;
    getline(cin, input);
    if (!input.empty()) question.optionA = input;

    cout << "选项B [" << question.optionB << "]: ";
    getline(cin, input);
    if (!input.empty()) question.optionB = input;

    cout << "选项C [" << question.optionC << "]: ";
    getline(cin, input);
    if (!input.empty()) question.optionC = input;

    cout << "选项D [" << question.optionD << "]: ";
    getline(cin, input);
    if (!input.empty()) question.optionD = input;

    // 修改答案
    string newAnswer;
    while (true) {
        cout << "\n正确答案 [" << question.answer << "] (输入A/B/C/D，回车保持原答案): ";
        getline(cin, newAnswer);

        if (newAnswer.empty()) {
            break; // 保持原答案
        }

        // 转换为大写
        transform(newAnswer.begin(), newAnswer.end(), newAnswer.begin(), ::toupper);

        if (newAnswer == "A" || newAnswer == "B" || newAnswer == "C" || newAnswer == "D") {
            question.answer = newAnswer;
            break;
        }
        else {
            cout << "错误：答案必须是A、B、C或D中的一个！" << endl;
        }
    }

    // 显示修改后的题目
    cout << "\n修改后的题目信息：" << endl;
    print_line('-', 40);
    cout << "题目ID: " << question.id << endl;
    cout << "题目内容: " << question.content << endl;
    cout << "选项A: " << question.optionA << endl;
    cout << "选项B: " << question.optionB << endl;
    cout << "选项C: " << question.optionC << endl;
    cout << "选项D: " << question.optionD << endl;
    cout << "正确答案: " << question.answer << endl;
    print_line('-', 40);

    // 确认保存
    cout << "\n确认保存修改吗？(y/n): ";
    string confirm;
    getline(cin, confirm);

    if (confirm == "y" || confirm == "Y") {
        if (saveQuestionsToFile(filename, questions)) {
            print_success("题目修改成功！");
        }
        else {
            print_error("保存失败！");
        }
    }
    else {
        print_warning("已取消修改。");
    }
}

// 学生记录管理相关函数（简化版）

bool validate_a_username(const string& a_username) {
    if (a_username.empty() || a_username.length() > 16) {
        return false;
    }

    for (char c : a_username) {
        if (!isalnum(c)) {  // 检查是否为字母或数字
            return false;
        }
    }

    return true;
}

// 验证密码（只能包含字母和数字，不超过16位）
bool validate_a_password(const string& a_password) {
    if (a_password.empty() || a_password.length() > 16) {
        return false;
    }

    for (char c : a_password) {
        if (!isalnum(c)) {  // 检查是否为字母或数字
            return false;
        }
    }

    return true;
}

// 保存管理员数据到文件
void save_admins(const vector<Admin>& admins) {
    ofstream file(ADMIN_FILE);

    if (!file) {
        cerr << "无法保存管理员数据！" << endl;
        return;
    }

    for (const auto& admin : admins) {
        string encrypted_username = encrypt_text(admin.a_username);
        string encrypted_password = encrypt_text(admin.a_password);
        file << encrypted_username << " " << encrypted_password << endl;
    }

    file.close();
}

// 从文件加载管理员数据
vector<Admin> load_admins() {
    vector<Admin> loaded_admins;
    ifstream file(ADMIN_FILE);

    if (!file) {
        // 文件不存在，创建默认管理员账户
        cout << "管理员数据文件不存在，创建默认管理员账户..." << endl;
        Admin ad;
        ad.a_username = "管理员ID";
        ad.a_password = "密码";
        loaded_admins.push_back(ad);
        save_admins(loaded_admins);
        return loaded_admins;
    }

    string encrypted_a_username, encrypted_a_password;
    while (file >> encrypted_a_username >> encrypted_a_password) {
        Admin admin;
        // 对加密的管理员用户名和密码进行解密
        admin.a_username = decrypt_text(encrypted_a_username);
        admin.a_password = decrypt_text(encrypted_a_password);
        loaded_admins.push_back(admin);
    }

    file.close();
    return loaded_admins;
}

// 检查管理员是否存在
bool check_admin_exists(const vector<Admin>& admins, const string& a_username) {
    for (const auto& admin : admins) {
        if (admin.a_username == a_username) {
            return true;
        }
    }
    return false;
}

// 添加新管理员
void add_admin(vector<Admin>& admins, const string& a_username, const string& a_password) {
    Admin new_admin;
    new_admin.a_username = a_username;
    new_admin.a_password = a_password;
    admins.push_back(new_admin);
}
// =================== 管理员数据管理函数 ===================






