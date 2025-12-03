#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

// 文本清洗函数：去除标点符号并转换为小写
string cleanWord(const string& word) {
    string cleaned;
    for (char c : word) {
        if (isalnum(c)) { // 只保留字母和数字
            cleaned += tolower(c);
        }
    }
    return cleaned;
}

// 加载停用词列表
unordered_map<string, bool> loadStopWords(const string& filename) {
    unordered_map<string, bool> stopWords;
    ifstream file(filename);
    string word;
    
    if (file.is_open()) {
        while (getline(file, word)) {
            stopWords[word] = true;
        }
        file.close();
    } else {
        cerr << "警告：无法打开停用词文件 " << filename << "，将不进行停用词过滤。" << endl;
    }
    
    return stopWords;
}

// 统计词频
unordered_map<string, int> countWordFrequency(const string& text, const unordered_map<string, bool>& stopWords) {
    unordered_map<string, int> wordFreq;
    string word;
    size_t start = 0;
    size_t end = 0;
    
    // 分词逻辑：按空白字符分割
    while (end <= text.size()) {
        if (end == text.size() || isspace(text[end])) {
            if (end > start) {
                string rawWord = text.substr(start, end - start);
                string cleanedWord = cleanWord(rawWord);
                
                // 过滤空字符串和停用词
                if (!cleanedWord.empty() && stopWords.find(cleanedWord) == stopWords.end()) {
                    wordFreq[cleanedWord]++;
                }
            }
            start = end + 1;
        }
        end++;
    }
    
    return wordFreq;
}

// 排序并获取前N个高频词
vector<pair<string, int>> getTopWords(const unordered_map<string, int>& wordFreq, int n) {
    vector<pair<string, int>> sortedWords(wordFreq.begin(), wordFreq.end());
    
    // 按词频降序排序
    sort(sortedWords.begin(), sortedWords.end(), 
        [](const pair<string, int>& a, const pair<string, int>& b) {
            return a.second > b.second;
        });
    
    // 只保留前N个
    if (sortedWords.size() > n) {
        sortedWords.resize(n);
    }
    
    return sortedWords;
}

// 绘制动态缩放直方图
void drawHistogram(const vector<pair<string, int>>& topWords, int maxBarLength = 50) {
    if (topWords.empty()) {
        cout << "没有数据可显示。" << endl;
        return;
    }
    
    // 找到最大词频
    int maxFreq = 0;
    for (const auto& pair : topWords) {
        if (pair.second > maxFreq) {
            maxFreq = pair.second;
        }
    }
    
    // 计算缩放比例
    double scale = static_cast<double>(maxBarLength) / maxFreq;
    
    cout << "\n=== 词频分布直方图 ===" << endl;
    for (const auto& pair : topWords) {
        int barLength = static_cast<int>(pair.second * scale);
        cout << pair.first << string(15 - pair.first.size(), ' ') << " | " 
             << string(barLength, '#') << " (" << pair.second << ")" << endl;
    }
}

// 导出统计结果到CSV文件
void exportToCSV(const unordered_map<string, int>& wordFreq, const string& filename) {
    ofstream file(filename);
    
    if (file.is_open()) {
        file << "单词,词频" << endl;
        for (const auto& pair : wordFreq) {
            file << pair.first << "," << pair.second << endl;
        }
        file.close();
        cout << "统计结果已导出到 " << filename << endl;
    } else {
        cerr << "错误：无法打开文件 " << filename << " 进行写入。" << endl;
    }
}

// 读取文本文件内容
string readTextFile(const string& filename) {
    ifstream file(filename);
    string text;
    string line;
    
    if (file.is_open()) {
        while (getline(file, line)) {
            text += line + " ";
        }
        file.close();
    } else {
        cerr << "错误：无法打开文本文件 " << filename << "。" << endl;
        exit(1);
    }
    
    return text;
}

int main() {
    string textFile, stopWordsFile, outputCSV;
    int topN;
    
    // 用户输入
    cout << "=== 文本词频统计与可视化工具 ===" << endl;
    cout << "请输入要分析的文本文件路径: ";
    getline(cin, textFile);
    
    cout << "请输入停用词文件路径(可选，直接回车跳过): ";
    getline(cin, stopWordsFile);
    
    cout << "请输入要显示的高频词数量: ";
    while (!(cin >> topN) || topN <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "请输入一个正整数: ";
    }
    cin.ignore(); // 忽略换行符
    
    cout << "请输入CSV输出文件路径(可选，直接回车跳过): ";
    getline(cin, outputCSV);
    
    // 加载停用词
    unordered_map<string, bool> stopWords;
    if (!stopWordsFile.empty()) {
        stopWords = loadStopWords(stopWordsFile);
    }
    
    // 读取文本文件
    string text = readTextFile(textFile);
    
    // 统计词频
    unordered_map<string, int> wordFreq = countWordFrequency(text, stopWords);
    
    // 获取前N个高频词
    vector<pair<string, int>> topWords = getTopWords(wordFreq, topN);
    
    // 显示结果
    cout << "\n=== 前 " << topN << " 个高频词 ===" << endl;
    for (size_t i = 0; i < topWords.size(); ++i) {
        cout << i + 1 << ". " << topWords[i].first << " - " << topWords[i].second << " 次" << endl;
    }
    
    // 绘制直方图
    drawHistogram(topWords);
    
    // 导出到CSV
    if (!outputCSV.empty()) {
        exportToCSV(wordFreq, outputCSV);
    }
    
    cout << "\n分析完成！" << endl;
    return 0;
}