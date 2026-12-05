class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        //pair each car's position with its speed
        vector<pair<int, int>> car_info;
        for(int i=0; i<position.size(); i++){
            car_info.push_back({position[i], speed[i]});
        }

        //sort the cars in descending order of position
        sort(car_info.rbegin(), car_info.rend());

        //init the stack
        vector<double> stack;

        //for each car
        for(auto &p: car_info){
            //compute the time it takes to reach the target
            //push this time onto a stack
            stack.push_back((double)(target - p.first)/p.second);

            //if the new car's time is less than or equal to the time before it, it catches up and merges with that fleet -> pop it from the stack.
            if(stack.size() >= 2 && stack.back() <= stack[stack.size() - 2]){
                stack.pop_back();
            }
        }

        //return stack size
        return stack.size();
    }
};
