#include <iostream>
#include <string> 
#include <stack> 
#include <queue>
#include <unordered_map>
#include <memory> 


//использую для получения ширины консольного буфера, для обрезки длинных строк при выводедерева 
#if defined(_WIN32) || defined(_WIN64)
#define CA_SYSTEM_WINDOWS
#include <windows.h>
#elif defined(__unix__) || defined(__unix) || defined(__APPLE__) || defined(__MACH__) || defined(__linux__)
#define CA_SYSTEM_POSIX
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>
#else
#define CA_SYSTEM_UNKNOWN
#endif

// Возвращает ширину консоли (количество колонок). Возврат -1 при ошибке.
// Используйте результат и обрезайте std::string до этого количества.
inline int get_console_width() {
#ifdef CA_SYSTEM_WINDOWS
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h == INVALID_HANDLE_VALUE) return -1;
    if (!GetConsoleScreenBufferInfo(h, &csbi)) return -1;
    return csbi.srWindow.Right - csbi.srWindow.Left + 1;
#elif defined(CA_SYSTEM_POSIX)
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) return -1;
    if (ws.ws_col == 0) return -1;
    return static_cast<int>(ws.ws_col);
#else
    (void)0; // no-op
    return -1;
#endif
}

using namespace std;

struct Node {
    size_t start;        // индекс '('
    size_t length;       // длина содержимого между скобками (без самих скобок)
    size_t depth;        // глубина/уровень элемента для вывода дерева
    vector<unique_ptr<Node>> children;
   
    Node* add_child(size_t start, size_t len)
    {
        children.emplace_back(make_unique<Node>(start, len, depth + 1));
        return children.back().get();
    }
    Node(size_t s = 0, size_t len = 0, size_t dep = 0) : start(s), length(len), depth(dep) {}
};
//результат после разбора строки
struct Result
{
    //для вывода виде дерева
    stack<Node*> dfsStack;
    //для вывода как в примере в задание
    queue<Node*> bfsQueue;
    unique_ptr<Node> root;
    void push(Node* n)
    {
        dfsStack.push(n);
        bfsQueue.push(n);
    }
    Result() : root() {
        root = make_unique<Node>(0, 0);
        push(root.get());
    };
};

//разбор строки , возвращает unique_ptr<Result>
unique_ptr<Result> build_tree(const string& s) 
{
  auto result = make_unique<Result>();
     stack<Node*> st;                      // стек временный указателей на текущие открытые узлы
 
    st.push(result->root.get());

    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '(') {
            // создаём временный узел с start = индекс открывающей скобки
            Node* newNode = st.top()->add_child(i, 0);
            st.push(newNode);     
        }
        else if (s[i] == ')') {
            if (st.size() > 1) { // если есть соответствующая открывающая
                Node* cur = st.top();              
                st.pop();
                result->push(cur);
                // длина содержимого между скобками (без самих скобок)
                size_t content_start = cur->start + 1;
                cur->length = (i > content_start) ? (i - content_start) : 0;
            }
        }
    }
    return result;
}



// Вспомогательная функция для вывода подстрок по диапазонам (не копирует строки)
void print_data(const string& s, const unique_ptr<Result>& result)
{
    int len = result->bfsQueue.size();
    for (int i = 0; i < len; i++)
    {
        Node* node = result->bfsQueue.front();
        result->bfsQueue.pop();
        cout << string(s.data() + node->start + 1, node->length) << "\n-\n";
    }
}


// Вспомогательная функция для вывода подстрок ввиде дерева
void print_tree(const string& s, const unique_ptr<Result>& result)
{
    int len = result->dfsStack.size();
    Node* node = result->dfsStack.top();
    unordered_map<int, int> depth_count;
    vector<pair<int, int>> depth_child_counts;
    //исходная строка
    cout << string(50, '-') << "\n";
    cout << s << '\n';
    cout << string(50, '-') << "\n";
    depth_count[0] = result->root->children.size();
    int w = get_console_width();

    for (int i = 0; i < len; i++)
    {
        node = result->dfsStack.top();
        result->dfsStack.pop();

        string perf = "", marker = "";

        for (int j = 0; j < (node->depth); j++)
        {
            if (depth_count.count(j) && depth_count[j] > 0)
            {          
                perf += "|";
            }
            else
            {              
                perf += "  ";
            }
        }

        if (node->depth == 0)
        {
            marker = "";
        }
        else
        {
            int pm = depth_count.count((node->depth) - 1) ? depth_count[(node->depth) - 1] : 0;
            marker = (pm > 1) ? "-" : "__";
        }

        //проверем и обрезаем строку если больше ширины буфера консоли + 5
        string strOut;
        if (node->length < (w - 5))
        {
            strOut = string(s.data() + node->start + 1, node->length);
        }
        else
        {
            strOut = string(s.data() + node->start + 1, w - 5) + "...";  //обрезка
        }
        cout << perf << marker << strOut << "\n";
        
        if (node->depth > 0 && depth_count.count((node->depth) - 1) && depth_count[(node->depth) - 1] > 0)
            depth_count[(node->depth) - 1]--;
        
        if (node->children.size() > 0)
        {
            depth_count[node->depth] += node->children.size();
        }
        else
        {
            depth_count.erase(node->depth);
        }

    }
}

 

int main() 
{
#ifdef CA_SYSTEM_UNKNOWN
    cout << "неизвестная система , выход";
    return -1;
#endif

#ifdef CA_SYSTEM_WINDOWS
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#endif

    string input;
    cout << "Введите строку:\n";
    getline(cin, input);
    unique_ptr<Result> result = build_tree(input);
    cout << string(50,'-') << "\n\t\tданные очередью как в задании\n" << string(50,'-');
    print_data(input, result);
    cout << string(50,'-') << "\n\t\tдерево\n" << string(50, '-') << "\n";
    print_tree(input, result);
    return 0;
}