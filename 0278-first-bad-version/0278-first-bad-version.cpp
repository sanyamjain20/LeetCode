class Solution {
public:
    int bs(int l, int r) {
        if (l >= r)
            return l;

        int m = l + (r - l) / 2;

        if (isBadVersion(m))
            return bs(l, m);
        else
            return bs(m + 1, r);
    }

    int firstBadVersion(int n) {
        return bs(1, n);
    }
};