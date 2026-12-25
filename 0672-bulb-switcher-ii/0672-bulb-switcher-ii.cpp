class Solution {
public:
    int flipLights(int n, int presses) {
        set<int> ans;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            int state = 0;

            for (int i = 0; i < min(n, 6); i++) {
                int on = 1;

                if (mask & 1)
                    on ^= 1;
                if ((mask & 2) && (i + 1) % 2 == 0)
                    on ^= 1;
                if ((mask & 4) && (i + 1) % 2 == 1)
                    on ^= 1;
                if ((mask & 8) && i % 3 == 0)
                    on ^= 1;

                if (on)
                    state |= (1 << i);
            }

            ans.insert(state);
        }

        return ans.size();
    }
};