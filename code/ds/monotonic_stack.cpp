template <class T>
vi next_greater(const vector<T>& a) {
  int n = (int)a.size();
  vi nge(n, n);
  stack<int> st;
  for (int i = 0; i < n; i++) {
    while (!st.empty() && a[st.top()] < a[i]) {
      nge[st.top()] = i;
      st.pop();
    }
    st.push(i);
  }
  return nge;
}

template <class T>
vi prev_greater(const vector<T>& a) {
  int n = (int)a.size();
  vi pge(n, -1);
  stack<int> st;
  for (int i = 0; i < n; i++) {
    while (!st.empty() && a[st.top()] <= a[i]) st.pop();
    if (!st.empty()) pge[i] = st.top();
    st.push(i);
  }
  return pge;
}
