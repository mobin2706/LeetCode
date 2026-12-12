class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0, second = 0;

        for (int x : nums) {
            long long num = abs((long long)x);

            if (num > first) {
                second = first;
                first = num;
            }
            else if (num > second) {
                second = num;
            }
        }

        return first * second * 100000LL;
    }
};