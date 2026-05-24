#include <iostream>
#include <sstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#define SERVER_BUILD
#include "main.cpp"

#pragma comment(lib, "ws2_32.lib")

using namespace std;



string escapeJson(const string& str) {
    string result;
    for (char c : str) {
        if      (c == '"')  result += "\\\"";
        else if (c == '\\') result += "\\\\";
        else if (c == '\n') result += "\\n";
        else if (c == '\r') result += "\\r";
        else if (c == '\t') result += "\\t";
        else                result += c;
    }
    return result;
}

string successJson(const string& mode, const string& infix,
                   const string& converted, double result) {
    stringstream ss;
    ss.precision(10);
    ss << "{\"success\":true"
       << ",\"mode\":\""      << escapeJson(mode)      << "\""
       << ",\"infix\":\""     << escapeJson(infix)     << "\""
       << ",\"converted\":\"" << escapeJson(converted) << "\""
       << ",\"result\":"      << result
       << "}";
    return ss.str();
}

string errorJson(const string& msg) {
    return "{\"success\":false,\"error\":\"" + escapeJson(msg) + "\"}";
}

// ── Request parser ────────────────────────────────────────────────────────────

pair<int, string> parseRequest(const string& body) {
    int mode = 0;
    string expression;

    size_t modePos = body.find("\"mode\":");
    if (modePos != string::npos) {
        size_t start = body.find(':', modePos) + 1;
        while (start < body.size() && !isdigit(body[start])) start++;
        if (start < body.size()) mode = stoi(body.substr(start, 1));
    }

    size_t exprPos = body.find("\"expression\":\"");
    if (exprPos != string::npos) {
        size_t start = exprPos + 14;
        size_t end   = body.find('"', start);
        if (end != string::npos) expression = body.substr(start, end - start);
    }

    return {mode, expression};
}

// ── Request handler ───────────────────────────────────────────────────────────

string handleRequest(const string& request) {
    const string corsHeaders =
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: POST, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n";

    // Handle CORS preflight
    if (request.find("OPTIONS") == 0) {
        return "HTTP/1.1 204 No Content\r\n" + corsHeaders + "\r\n";
    }

    size_t bodyStart = request.find("\r\n\r\n");
    if (bodyStart == string::npos) {
        return "HTTP/1.1 400 Bad Request\r\n" + corsHeaders +
               "Content-Type: application/json\r\n\r\n" +
               errorJson("Invalid HTTP request");
    }

    string body = request.substr(bodyStart + 4);
    auto [choice, expression] = parseRequest(body);

    string json;

    if (expression.empty() || choice == 0) {
        json = errorJson("Missing mode or expression");
    } else {
        CheckParentheses check;
        if (!check.balanced(expression)) {
            json = errorJson("Unbalanced parentheses in expression");
        } else if (choice == 1) {
            InfixToPrefix   converter;
            PrefixEvaluation evaluator;
            string prefixExp = converter.infToPre(expression);
            double result    = evaluator.prefixEvaluate(prefixExp);
            json = successJson("Prefix", expression, prefixExp, result);
        } else if (choice == 2) {
            InfixToPostfix    converter;
            PostfixEvaluation evaluator;
            string postfixExp = converter.infToPost(expression);
            double result     = evaluator.postfixEvaluate(postfixExp);
            json = successJson("Postfix", expression, postfixExp, result);
        } else {
            json = errorJson("Invalid mode — choose 1 (Prefix) or 2 (Postfix)");
        }
    }

    return "HTTP/1.1 200 OK\r\n" + corsHeaders +
           "Content-Type: application/json\r\n\r\n" + json;
}

// ── Entry point ───────────────────────────────────────────────────────────────

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "WSAStartup failed\n";
        return 1;
    }

    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        cerr << "socket() failed\n";
        WSACleanup();
        return 1;
    }

    // Allow port reuse so restarts don't hit "address already in use"
    int opt = 1;
    setsockopt(listenSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    sockaddr_in serverAddr{};
    serverAddr.sin_family      = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serverAddr.sin_port        = htons(8888);

    if (bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "bind() failed: " << WSAGetLastError() << "\n";
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    listen(listenSocket, SOMAXCONN);
    cout << "Server running on http://localhost:8888\n";
    cout << "Open index.html in your browser and start calculating!\n";

    while (true) {
        SOCKET clientSocket = accept(listenSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) continue;

        char buffer[4096] = {};
        int  bytes        = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (bytes > 0) {
            string response = handleRequest(string(buffer, bytes));
            send(clientSocket, response.c_str(), (int)response.size(), 0);
        }

        closesocket(clientSocket);
    }

    closesocket(listenSocket);
    WSACleanup();
    return 0;
}