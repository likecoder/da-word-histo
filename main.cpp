#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>
#include <string>
#include <limits>
#include <cstdlib>

using namespace std;

// 清洗单词：去除首尾标点，转换为小写
string cleanWord(const string& word) {
    if (word.empty()) return "";
    
    size_t start = 0;
    size_t end = word.size() - 1;
    
    // 去除开头的标点符号
    while (start <= end && ispunct(static_cast<unsigned char>(word[start]))) {
        start++;
    }
    
    // 去除结尾的标点符号
    while (end >= start && ispunct(static_cast<unsigned char>(word[end]))) {
        end--;
    }
    
    if (start > end) return "";
    
    // 转换为小写
    string cleaned = word.substr(start, end - start + 1);
    transform(cleaned.begin(), cleaned.end(), cleaned.begin(), ::tolower);
    
    return cleaned;
}

// 加载停用词
unordered_set<string> loadStopWords(const string& filename) {
    unordered_set<string> stopWords;
    ifstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Warning: Could not open stopwords file " << filename << endl;
        return stopWords;
    }
    
    string word;
    while (file >> word) {
        stopWords.insert(word);
    }
    
    file.close();
    return stopWords;
}

// 比较函数：按词频降序排序
bool compareByFrequency(const pair<string, int>& a, const pair<string, int>& b) {
    return a.second > b.second;
}

// 绘制直方图
void drawHistogram(const vector<pair<string, int>>& topWords, int maxBarWidth = 50) {
    if (topWords.empty()) {
        cout << "Not enough data to draw histogram" << endl;
        return;
    }
    
    // 找到最大词频
    int maxFrequency = topWords[0].second;
    
    // 计算缩放比例
    double scale = static_cast<double>(maxBarWidth) / maxFrequency;
    
    // 找到最长的单词长度
    size_t maxWordLength = 0;
    for (const auto& pair : topWords) {
        maxWordLength = max(maxWordLength, pair.first.size());
    }
    
    cout << endl << "Word Frequency Histogram:" << endl;
    cout << "=" << string(maxWordLength + maxBarWidth + 10, '=') << endl;
    
    for (const auto& pair : topWords) {
        string word = pair.first;
        int frequency = pair.second;
        int barLength = static_cast<int>(frequency * scale);
        
        // 对齐单词
        cout << word << string(maxWordLength - word.size() + 3, ' ');
        
        // 绘制条形图
        cout << "[" << string(barLength, '*') << string(maxBarWidth - barLength, ' ') << "]";
        
        // 显示频率
        cout << "  " << frequency << endl;
    }
    
    cout << "=" << string(maxWordLength + maxBarWidth + 10, '=') << endl;
}

// 导出到CSV文件
void exportToCSV(const unordered_map<string, int>& wordCounts, const string& filename) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Error: Could not create CSV file " << filename << endl;
        return;
    }
    
    // 写入表头
    file << "Word,Frequency" << endl;
    
    // 转换为向量并排序
    vector<pair<string, int>> sortedWords(wordCounts.begin(), wordCounts.end());
    sort(sortedWords.begin(), sortedWords.end(), compareByFrequency);
    
    // 写入数据
    for (const auto& pair : sortedWords) {
        file << pair.first << "," << pair.second << endl;
    }
    
    file.close();
    cout << "Successfully exported to " << filename << endl;
}

int main(int argc, char* argv[]) {
    string inputFilename, stopWordsFilename, outputFilename;
    int topN = 10;
    
    // 处理命令行参数
    if (argc >= 2) {
        inputFilename = argv[1];
        if (argc >= 3) {
            stopWordsFilename = argv[2];
            if (argc >= 4) {
                topN = atoi(argv[3]);
                if (topN <= 0) topN = 10;
                if (argc >= 5) {
                    outputFilename = argv[4];
                }
            }
        }
    } else {
        // 获取用户输入
        cout << "请输入要分析的文本文件路径：";
        getline(cin, inputFilename);
        
        cout << "请输入停用词文件路径（按回车跳过）：";
        getline(cin, stopWordsFilename);
        
        cout << "请输入要显示的高频词数量：";
        while (!(cin >> topN) || topN <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "请输入有效的数字（大于0）：";
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略换行符
        
        cout << "请输入输出CSV文件路径（按回车跳过）：";
        getline(cin, outputFilename);
    }
    
    // 加载停用词
    unordered_set<string> stopWords;
    if (!stopWordsFilename.empty()) {
        stopWords = loadStopWords(stopWordsFilename);
    }
    
    // 统计词频
    unordered_map<string, int> wordCounts;
    ifstream inputFile(inputFilename);
    
    if (!inputFile.is_open()) {
        cerr << "Error: Could not open input file " << inputFilename << endl;
        return 1;
    }
    
    string line, word;
    while (getline(inputFile, line)) {
        istringstream iss(line);
        while (iss >> word) {
            string cleanedWord = cleanWord(word);
            if (!cleanedWord.empty() && stopWords.find(cleanedWord) == stopWords.end()) {
                wordCounts[cleanedWord]++;
            }
        }
    }
    
    inputFile.close();
    
    if (wordCounts.empty()) {
        cout << "No valid words found" << endl;
        return 0;
    }
    
    // 排序并获取前N个
    vector<pair<string, int>> sortedWords(wordCounts.begin(), wordCounts.end());
    sort(sortedWords.begin(), sortedWords.end(), compareByFrequency);
    
    if (topN > sortedWords.size()) {
        topN = sortedWords.size();
        cout << "Note: Actual number of words is less than requested, showing all " << topN << " words" << endl;
    }
    
    vector<pair<string, int>> topWords(sortedWords.begin(), sortedWords.begin() + topN);
    
    // 显示统计信息
    cout << endl << "Text Analysis Results:" << endl;
    cout << "Total words: " << wordCounts.size() << endl;
    cout << "Showing top " << topN << " frequent words:" << endl;
    
    // 绘制直方图
    drawHistogram(topWords);
    
    // 导出到CSV
    if (!outputFilename.empty()) {
        exportToCSV(wordCounts, outputFilename);
    }
    
    return 0;
}
