string baseTransform(string num, int b1, int b2) { // digits 0-9A-Z, arbitrary length (bigint division)
    auto val = [](char c) { return isdigit(c) ? c - '0' : toupper(c) - 'A' + 10; };
    auto chr = [](int v) { return (char)(v < 10 ? v + '0' : v - 10 + 'A'); };
    vector<int> d; for (char c : num) d.push_back(val(c));
    string res;
    while (!d.empty()) {
        ll rem = 0; vector<int> nd;
        for (int x : d) { ll cur = x + rem * b1; if (!nd.empty() || cur / b2) nd.push_back(cur / b2); rem = cur % b2; }
        res += chr(rem); d = nd;
    }
    reverse(res.begin(), res.end());
    return res.empty() ? "0" : res;
} // binary of ll: bitset<64>(x).to_string()
