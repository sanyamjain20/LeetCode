class Solution {
public:
    string resultingString(string s) {
        string st;

        for (char c : s) {
            if (!st.empty()) {
                char x = st.back();

                if (abs(x - c) == 1 || abs(x - c) == 25) {
                    st.pop_back();
                    continue;
                }
            }

            st.push_back(c);
        }

        return st;
    }
};