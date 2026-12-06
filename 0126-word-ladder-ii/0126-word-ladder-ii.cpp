class Solution {
public:
    unordered_map<string, vector<string>> parent;
    vector<vector<string>> ans;

    void dfs(string word, string beginWord, vector<string>& path) {
        if (word == beginWord) {
            vector<string> temp = path;
            reverse(temp.begin(), temp.end());
            ans.push_back(temp);
            return;
        }

        for (auto &p : parent[word]) {
            path.push_back(p);
            dfs(p, beginWord, path);
            path.pop_back();
        }
    }

    vector<vector<string>> findLadders(string beginWord, string endWord,
                                       vector<string>& wordList) {
        parent.clear();
        ans.clear();

        unordered_set<string> s(wordList.begin(), wordList.end());

        if (!s.count(endWord))
            return ans;

        queue<string> q;
        q.push(beginWord);

        unordered_set<string> visited;
        visited.insert(beginWord);

        bool found = false;

        while (!q.empty() && !found) {
            int sz = q.size();
            unordered_set<string> used;

            while (sz--) {
                string curr = q.front();
                q.pop();

                string w = curr;

                for (int i = 0; i < w.size(); i++) {
                    char original = w[i];

                    for (char ch = 'a'; ch <= 'z'; ch++) {
                        if (ch == original) continue;

                        w[i] = ch;

                        if (s.count(w) && !visited.count(w)) {
                            parent[w].push_back(curr);
                            used.insert(w);

                            if (w == endWord)
                                found = true;
                        }
                    }

                    w[i] = original;
                }
            }

            for (auto &word : used) {
                visited.insert(word);
                q.push(word);
            }
        }

        if (found) {
            vector<string> path = {endWord};
            dfs(endWord, beginWord, path);
        }

        return ans;
    }
};