#pragma once

#include <string>
#include <vector>
#include <queue>
#include <unordered_map>

namespace algo_combo {

// ============ Trie 节点 ============
struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEnd = false;
};

// ============ Trie 前缀树 ============
class Trie {
    TrieNode* root;
    void clear(TrieNode* node) {
        for (auto& p : node->children) clear(p.second);
        delete node;
    }
public:
    Trie() : root(new TrieNode()) {}
    ~Trie() { clear(root); }
    void insert(const std::string& word) {
        TrieNode* cur = root;
        for (char c : word) {
            if (!cur->children.count(c))
                cur->children[c] = new TrieNode();
            cur = cur->children[c];
        }
        cur->isEnd = true;
    }
    bool search(const std::string& word) const {
        TrieNode* cur = root;
        for (char c : word) {
            if (!cur->children.count(c)) return false;
            cur = cur->children.at(c);
        }
        return cur->isEnd;
    }
    bool startsWith(const std::string& prefix) const {
        TrieNode* cur = root;
        for (char c : prefix) {
            if (!cur->children.count(c)) return false;
            cur = cur->children.at(c);
        }
        return true;
    }
};

// ============ AC 自动机（多模式匹配） ============
struct AhoNode {
    std::unordered_map<char, AhoNode*> children;
    AhoNode* fail = nullptr;
    int output = 0; // 以该节点结尾的模式串数量
};

class ACAutomaton {
    AhoNode* root;
    void clear(AhoNode* node) {
        for (auto& p : node->children) clear(p.second);
        delete node;
    }
public:
    ACAutomaton() : root(new AhoNode()) {}
    ~ACAutomaton() { clear(root); }
    void insert(const std::string& pattern) {
        AhoNode* cur = root;
        for (char c : pattern) {
            if (!cur->children.count(c))
                cur->children[c] = new AhoNode();
            cur = cur->children[c];
        }
        cur->output++;
    }
    void build() {
        std::queue<AhoNode*> q;
        for (auto& p : root->children) {
            p.second->fail = root;
            q.push(p.second);
        }
        while (!q.empty()) {
            AhoNode* u = q.front(); q.pop();
            for (auto& [c, v] : u->children) {
                AhoNode* f = u->fail;
                while (f != root && !f->children.count(c))
                    f = f->fail;
                if (f->children.count(c))
                    v->fail = f->children[c];
                else
                    v->fail = root;
                v->output += v->fail->output;
                q.push(v);
            }
        }
    }
    // 查询文本中所有模式串的匹配总次数
    int query(const std::string& text) {
        int ans = 0;
        AhoNode* cur = root;
        for (char c : text) {
            while (cur != root && !cur->children.count(c))
                cur = cur->fail;
            if (cur->children.count(c))
                cur = cur->children[c];
            ans += cur->output;
        }
        return ans;
    }
};

} // namespace algo_combo
