class KthLargest {
public:
    // core intuition: Use a min heap of size k, to maintain the k largest elements in the stream
    // Min heap as the root always contains the smallest element in the heap. since we maintain the k largest elements, the smallest among them is the kth largest element overall. therefore the root gives us our answer in O(1)

    int k;

    //intitialize a min heap
    priority_queue<int, vector<int>, greater<int>> minHeap;

    KthLargest(int k, vector<int>& nums) {
        this->k = k;

        //insert each element from nums to the heap
        for(int num: nums){
            //insert the current element into the min heap
            minHeap.push(num);

            //if the heap size exceeds k, remove the smallest element.
            //this ensures that we retain only the k largest elements.
            if(minHeap.size() > k){
                minHeap.pop();
            }
        }
    }
    
    int add(int val) {
        // insert the new value into the heap
        minHeap.push(val);

        //if the heap size exceeds k, remove the smallest element.
        if(minHeap.size() > k){
            minHeap.pop();
        }

        //the root is the smallest among the k largest elements
        //therefore it represents the kth largest element.
        return minHeap.top();
    }
};
