void next_binary(std::vector<int>& v) {
    int cur, next;
    v[v.size() - 1]++;
    for(int i = v.size() - 1; i >= 0; i--) {
        cur = v[i] % 2, next = v[i] / 2;
        v[i] = cur;
        if(i - 1 >= 0) v[i-1] += next;
    }
}