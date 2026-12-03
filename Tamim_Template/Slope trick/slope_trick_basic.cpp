// min sum |a_i - b_i| so that b is non-decreasing, O(n log n). strictly increasing: use a_i - i
// max-heap = breakpoints of the convex cost function; a violation pays (top - x) and moves top down to x
ll make_non_decreasing(const vector<ll> &a) {
    priority_queue<ll> pq; ll total_moves = 0;
    for (ll x : a) {
        pq.push(x);
        if (pq.top() > x) total_moves += pq.top() - x, pq.pop(), pq.push(x);
    }
    return total_moves;
}
