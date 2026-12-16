// BFS completa su griglia R x C (4 direzioni, muri = '#')
const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};
const char DMV[4] = {'U', 'D', 'L', 'R'};

struct GridBFS {
  vector<vi> dist, from; // dist = -1 se irraggiungibile
};

GridBFS bfs_grid(const vector<string>& g, int sr, int sc,
                 char wall = '#') {
  int R = (int)g.size(), C = (int)g[0].size();
  GridBFS res{vector<vi>(R, vi(C, -1)),
              vector<vi>(R, vi(C, -1))};
  if (g[sr][sc] == wall) return res;
  queue<pii> q;
  res.dist[sr][sc] = 0;
  q.push({sr, sc});
  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop();
    for (int d = 0; d < 4; d++) {
      int nr = r + DR[d], nc = c + DC[d];
      if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
      if (g[nr][nc] == wall || res.dist[nr][nc] != -1) continue;
      res.dist[nr][nc] = res.dist[r][c] + 1;
      res.from[nr][nc] = d;
      q.push({nr, nc});
    }
  }
  return res;
}

string grid_path(int sr, int sc, int tr, int tc,
                 const vector<vi>& from) {
  if ((tr != sr || tc != sc) && from[tr][tc] == -1) return "";
  string path;
  for (int r = tr, c = tc; r != sr || c != sc; ) {
    int d = from[r][c];
    path.push_back(DMV[d]);
    r -= DR[d];
    c -= DC[d];
  }
  reverse(path.begin(), path.end());
  return path;
}
