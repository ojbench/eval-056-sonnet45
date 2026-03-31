#include <iostream>
#include <set>
#include <algorithm>

using namespace std;

struct Interval {
    int left, right;

    Interval(int l, int r) : left(l), right(r) {}

    // For set ordering: sort by left endpoint, then by right endpoint
    bool operator<(const Interval& other) const {
        if (left != other.left) {
            return left < other.left;
        }
        return right < other.right;
    }
};

class SkipClassSystem {
private:
    set<Interval> intervals;

public:
    // Operation A: Add a skippable class at [l, r], removing conflicting ones
    int addSkippableClass(int l, int r) {
        int removedCount = 0;

        // Find all intervals that conflict with [l, r]
        // An interval [a, b] conflicts with [l, r] if they overlap
        // Overlap condition: NOT (b < l OR a > r)
        // Which means: a <= r AND b >= l

        auto it = intervals.begin();
        while (it != intervals.end()) {
            // Check if current interval overlaps with [l, r]
            if (it->left <= r && it->right >= l) {
                // There's an overlap, remove this interval
                it = intervals.erase(it);
                removedCount++;
            } else {
                ++it;
            }
        }

        // After removing conflicts, add the new interval
        intervals.insert(Interval(l, r));

        return removedCount;
    }

    // Operation B: Return current total number of activities
    int getTotalActivities() {
        return intervals.size();
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    SkipClassSystem system;

    for (int i = 0; i < n; i++) {
        char operation;
        cin >> operation;

        if (operation == 'A') {
            int l, r;
            cin >> l >> r;

            int removed = system.addSkippableClass(l, r);

            cout << removed << '\n';
        } else if (operation == 'B') {
            cout << system.getTotalActivities() << '\n';
        }
    }

    return 0;
}
