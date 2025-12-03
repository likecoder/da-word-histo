#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>
#include <iterator>
#include <iomanip>

using namespace std;

// 函数声明
string clean_word(string word);
unordered_set<string> load_stopwords(const string& filename);
vector<pair<string, int>> get_top_n_words(const unordered_map<string, int>& word_count, int n);
void draw_histogram(const vector<pair<string, int>>& top_words, int max_width = 80);
void export_to_csv(const unordered_map<string, int>& word_count, const string& filename);

int main() {
    string text_file;
    string stopwords_file = "stopwords.txt";
    string output_csv = "word_count.csv";
    int top_n = 10;

    // 获取用户输入
    cout << "请输入要分析的文本文件路径: ";
    getline(cin, text_file);

    cout << "请输入要显示的高频词数量 (默认10): ";
    string input;
    getline(cin, input);
    if (!input.empty()) {
        top_n = stoi(input);
    }

    // 加载停用词
    unordered_set<string> stopwords = load_stopwords(stopwords_file);
    if (stopwords.empty()) {
        cerr << "警告: 无法加载停用词文件 " << stopwords_file << endl;
    }

    // 读取文本文件并统计词频
    unordered_map<string, int> word_count;
    ifstream file(text_file);

    if (file.is_open()) {
        string word;
        while (file >> word) {
            string cleaned_word = clean_word(word);
            if (cleaned_word.length() > 0 && stopwords.find(cleaned_word) == stopwords.end()) {
                word_count[cleaned_word]++;
            }
        }
        file.close();
    } else {
        cerr << "错误: 无法打开文件 " << text_file << endl;
        return 1;
    }

    // 显示统计结果
    cout << endl << "=== 词频统计结果 ===" << endl;
    cout << "总单词数: " << word_count.size() << endl;

    // 获取前N个高频词
    vector<pair<string, int>> top_words = get_top_n_words(word_count, top_n);

    // 绘制直方图
    draw_histogram(top_words);

    // 导出到CSV文件
    export_to_csv(word_count, output_csv);
    cout << endl << "统计结果已导出到: " << output_csv << endl;

    return 0;
}

// 清洗单词：去除首尾标点符号并转换为小写
string clean_word(string word) {
    // 去除首尾标点符号
    auto start = word.begin();
    while (start != word.end() && ispunct(static_cast<unsigned char>(*start))) {
        start++;
    }

    auto end = word.end();
    do {
        end--;
    } while (distance(start, end) > 0 && ispunct(static_cast<unsigned char>(*end)));

    string cleaned_word(start, end + 1);

    // 转换为小写
    transform(cleaned_word.begin(), cleaned_word.end(), cleaned_word.begin(),
              [](unsigned char c) { return tolower(c); });

    return cleaned_word;
}

// 加载停用词列表
unordered_set<string> load_stopwords(const string& filename) {
    unordered_set<string> stopwords;
    ifstream file(filename);

    if (file.is_open()) {
        string word;
        while (getline(file, word)) {
            stopwords.insert(word);
        }
        file.close();
    }

    return stopwords;
}

// 获取前N个高频词
vector<pair<string, int>> get_top_n_words(const unordered_map<string, int>& word_count, int n) {
    // 将哈希表转换为向量
    vector<pair<string, int>> word_list(word_count.begin(), word_count.end());

    // 按照词频从高到低排序
    sort(word_list.begin(), word_list.end(),
         [](const pair<string, int>& a, const pair<string, int>& b) {
             if (a.second != b.second) {
                 return a.second > b.second;
             } else {
                 // 如果词频相同，按照字母顺序排序
                 return a.first < b.first;
             }
         });

    // 只保留前N个词
    if (n < word_list.size()) {
        word_list.resize(n);
    }

    return word_list;
}

// 绘制直方图
void draw_histogram(const vector<pair<string, int>>& top_words, int max_width) {
    if (top_words.empty()) {
        cout << "没有足够的数据绘制直方图。" << endl;
        return;
    }

    // 计算最大词频
    int max_count = top_words[0].second;

    // 计算每个词的显示宽度和直方图的缩放比例
    int max_word_length = 0;
    for (const auto& pair : top_words) {
        max_word_length = max(max_word_length, static_cast<int>(pair.first.length()));
    }

    // 直方图可用的宽度
    int available_width = max_width - max_word_length - 5; // 5是分隔符和间距

    if (available_width <= 0) {
        cout << "屏幕宽度不足，无法绘制直方图。" << endl;
        return;
    }

    // 绘制直方图
    cout << endl << "=== 高频词直方图 ===" << endl;
    for (const auto& pair : top_words) {
        // 计算当前词的直方图长度
        int bar_length = (static_cast<double>(pair.second) / max_count) * available_width;

        // 确保至少有一个字符
        if (bar_length == 0 && pair.second > 0) {
            bar_length = 1;
        }

        // 打印词和直方图
        cout << left << setw(max_word_length) << pair.first << " | ";
        cout << string(bar_length, '#') << " (" << pair.second << ")" << endl;
    }
}

// 导出统计结果到CSV文件
void export_to_csv(const unordered_map<string, int>& word_count, const string& filename) {
    ofstream file(filename);

    if (file.is_open()) {
        // 写入表头
        file << "单词,词频" << endl;

        // 将哈希表转换为向量并排序
        vector<pair<string, int>> word_list(word_count.begin(), word_count.end());

        // 按照词频从高到低排序
        sort(word_list.begin(), word_list.end(),
             [](const pair<string, int>& a, const pair<string, int>& b) {
                 if (a.second != b.second) {
                     return a.second > b.second;
                 } else {
                     return a.first < b.first;
                 }
             });

        // 写入数据
        for (const auto& pair : word_list) {
            file << pair.first << "," << pair.second << endl;
        }

        file.close();
    } else {
        cerr << "错误: 无法创建文件 " << filename << endl;
    }
}
