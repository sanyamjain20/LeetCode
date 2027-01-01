// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int bs(int l, int r) {
        if (l>= r)
            return l;
        int m = l + (r - l) / 2;
        if (isBadVersion(m)) {
            if (m > 1 && !isBadVersion(m - 1))
                return m;
            else
                return bs(l, m - 1);
        } else {
            return bs(m + 1, r);
        }
    }
    int firstBadVersion(int n) { return bs(1, n); }
};