class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long totalSum = 0;
        for (int x : nums) {
            totalSum += x;
        }

        long long leftSum = 0;
        long long minDiff = LLONG_MAX;
        int bestIdx = 0;

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            long long leftAvg = leftSum / (i + 1);

            long long rightAvg = 0;
            if (i < n - 1) {
                long long rightSum = totalSum - leftSum;
                rightAvg = rightSum / (n - i - 1);
            }

            long long diff = llabs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                bestIdx = i;
            }
        }

        return bestIdx;
    }
};