class MedianFinder {
public:
    //left min heap
    priority_queue<double> left_min_heap;
    priority_queue<double, vector<double>, greater<double>> right_max_heap;

    MedianFinder() {
        
    }
    
    void addNum(int num) {
        if(left_min_heap.empty() || num < left_min_heap.top()){
            left_min_heap.push(num);
        } else {
            right_max_heap.push(num);
        }

        //always maintain the number of elements in left heap 1 greater than right heap

        //if the size increases more than 1
        if(left_min_heap.size() > right_max_heap.size() + 1){
            right_max_heap.push(left_min_heap.top());
            left_min_heap.pop();
        } else if(left_min_heap.size() < right_max_heap.size()){
            left_min_heap.push(right_max_heap.top());
            right_max_heap.pop();
        }
    }
    
    double findMedian() {
        if(left_min_heap.size() == right_max_heap.size()){
            double median = (left_min_heap.top() + right_max_heap.top())/2;
            return median;
        } else {
            return left_min_heap.top();
        }
    }
};
