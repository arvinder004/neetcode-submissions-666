class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> minHeap;

        for(int num: nums){
            //push the current number
            minHeap.push(num);

            //if size exceeds k remove the smallest
            if(minHeap.size() > k){
                minHeap.pop();
            }
        }
        return minHeap.top();

    }
};
