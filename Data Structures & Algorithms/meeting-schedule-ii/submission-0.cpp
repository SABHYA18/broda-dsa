/**
 * Definition of Interval:
 * class Interval {
 * public:
 *     int start, end;
 *     Interval(int start, int end) {
 *         this->start = start;
 *         this->end = end;
 *     }
 * }
 */

class Solution {
public:
    int minMeetingRooms(vector<Interval>& intervals) {
        if(intervals.size()==0) return 0;

        priority_queue<int, vector<int>, greater<int>> minHeap;
        sort(intervals.begin(), intervals.end(), [](const Interval& a, const Interval& b) {
            return a.start < b.start;
        });

        minHeap.push(intervals[0].end);

        for(int i = 1; i<intervals.size(); i++){
            int currStart = intervals[i].start;
            int currEnd = intervals[i].end;

            if(minHeap.top()<=currStart){
                minHeap.pop();
            }

            minHeap.push(currEnd);
        }
        return minHeap.size();
    }
};
