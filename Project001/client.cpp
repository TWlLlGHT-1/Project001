#include <iostream>
#include <string>
#include "include/httplib/httplib.h"
#include "include/nlohmann/json.hpp"

using namespace std;
using namespace httplib;
using json = nlohmann::json;

// 辅助函数：打印测试结果
void assert_status(const Result& res, int expected_code, const string& test_name) {
    if (res && res->status == expected_code) {
        cout << "[PASS] " << test_name << endl;
        // 可选：打印服务器返回的内容
        // cout << "   Server replied: " << res->body << endl;
    } else {
        cout << "[FAIL] " << test_name << " (Expected " << expected_code 
             << ", got " << (res ? to_string(res->status) : "No Response") << ")" << endl;
        if (res) cout << "   Body: " << res->body << endl;
    }
}

int main() {
    // 1. 创建客户端，连接到本机 8080 端口
    Client cli("localhost", 8080);

    cout << "=== 开始测试服务器接口 ===" << endl;

    // ==========================================
    // 测试 1: 获取所有城市 (GET)
    // ==========================================
    auto res1 = cli.Get("/getAllCities");
    assert_status(res1, 200, "获取城市列表");
    cout << "=== 测试结束 ===" << endl;

    return 0;
}