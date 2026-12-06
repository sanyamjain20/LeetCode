class Solution {
public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {
        unordered_set<string> s;
        s.insert(wordList.begin(), wordList.end());
        s.erase(beginWord);
        queue<pair<string, int>> q;
        q.push({beginWord, 1});
        while (!q.empty()) {
            string w = q.front().first;
            int l = q.front().second;
            q.pop();
            if (w == endWord)
                return l;
            for (int i = 0; i < w.length(); i++) {
                char c = w[i];
                for (char ch = 'a'; ch <= 'z'; ch++) {
                    w[i] = ch;
                    if (s.find(w) != s.end()) {
                        q.push({w, l + 1});
                        s.erase(w);
                    }
                }
                w[i] = c;
            }
        }
        return 0;
    }
};