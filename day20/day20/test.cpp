class Solution {
public:
    vector<vector<bool>> vis;
    int m, n;
    int dx[4] = { 0,0,1,-1 };
    int dy[4] = { 1,-1,0,0 };
    typedef pair<int, int>PII;
    int bfs(vector<vector<int>>& grid, int sr, int sc)
    {
        int count = 0;
        //需要队列来辅助
        queue<PII>q;
        //将第一次遇到到的陆地入队列,只要入队列了，就说明该陆地已经扩展过了
        q.push({ sr,sc });
        vis[sr][sc] = true;
        count++;
        while (!q.empty())
        {
            //首先获取出入队列的陆地
            auto [a, b] = q.front();
            q.pop();
            //然后将该陆地的四个方向的没有扩展过的陆地入队列
            for (int i = 0; i < 4; i++)
            {
                int x = a + dx[i], y = b + dy[i];
                if (x >= 0 && x < m && y >= 0 && y < n && grid[x][y] == 1 && vis[x][y] == false)
                {
                    q.push({ x,y });
                    //入队列后，将相当该陆地已经扩展，于多了一个陆地，需要++；
                    vis[x][y] = true;
                    count++;
                }
            }
        }
        return count;
    }
    int maxAreaOfIsland(vector<vector<int>>& grid)
    {
        int max = 0;
        m = grid.size(), n = grid[0].size();
        //与计算岛屿的数量一样，只不过在计算的过程中添加一个计数器
        //需要一个vis数组，记录该陆地是否扩展过
        vis.resize(m);
        for (int i = 0; i < m; i++)
        {
            vis[i].resize(n);
        }
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                vis[i][j] = false;
            }
        }
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                cout << vis[i][j];
                //从左遍历,只要遇到没有扩展过的陆地就进行扩展
                if (grid[i][j] == 1 && vis[i][j] == false)
                {
                    int ret = bfs(grid, i, j);
                    if (max < ret)max = ret;
                }
            }

        }
        return max;
    }
};
class Solution {
public:
    int m, n;
    int dx[4] = { 1,-1,0,0 };
    int dy[4] = { 0,0,1,-1 };
    typedef pair<int, int>PII;
    vector<vector<bool>>vis;
    void solve(vector<vector<char>>& board)
    {
        m = board.size(), n = board[0].size();
        vis.resize(m);
        for (int i = 0; i < m; i++)vis[i].resize(n);
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                vis[i][j] = false;
            }
        }
        //对矩阵的四个边进行遍历处理，遇到0则进行bfs找到靠边的区域
        for (int i = 0; i < m; i++)
        {
            if (board[i][0] == 'O')bfs(board, i, 0);
            if (board[i][n - 1] == 'O')bfs(board, i, n - 1);
        }
        for (int j = 0; j < n; j++)
        {
            if (board[0][j] == 'O')bfs(board, 0, j);
            if (board[m - 1][j] == 'O')bfs(board, m - 1, j);
        }
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (board[i][j] == 'O')board[i][j] = 'X';
                if (board[i][j] == '?')board[i][j] = 'O';
            }
        }
    }
    void bfs(vector<vector<char>>& board, int sr, int sc)
    {
        queue<PII>q;
        q.push({ sr,sc });
        vis[sr][sc] = true;//记录该陆地被扩展过
        //并将该靠边的陆地区域设置位？
        board[sr][sc] = '?';
        while (!q.empty())
        {
            auto [a, b] = q.front();
            q.pop();
            for (int i = 0; i < 4; i++)
            {
                int x = a + dx[i], y = b + dy[i];
                if (x >= 0 && x < m && y >= 0 && y < n && board[x][y] == 'O' && vis[x][y] == false)
                {
                    q.push({ x,y });
                    vis[x][y] = true;
                    board[x][y] = '?';
                }
            }
        }
    }
};
class Solution {
public:
    int dx[4] = { 1,-1,0,0 };
    int dy[4] = { 0,0,1,-1 };
    bool vis[101][101];
    int m, n;
    int nearestExit(vector<vector<char>>& maze, vector<int>& entrance)
    {
        //从当前小人结点开始bfs
        return bfs(maze, entrance[0], entrance[1]);
    }
    int bfs(vector<vector<char>>& maze, int sr, int sc)
    {
        m = maze.size(), n = maze[0].size();
        int ret = 0;
        queue<pair<int, int>> q;
        //首先将当前结点入队列
        q.push({ sr,sc });
        //结点入队列后，就表明该结点已经遍历过
        vis[sr][sc] = true;
        while (q.size())
        {
            ret++;
            //首先求出队列的长度
            int sz = q.size();
            //然后循环将队列中存在的结点一同出掉
            for (int i = 0; i < sz; i++)
            {

                //在出掉的同时要把该结点能通过的四个位置入进来(前提是没有遍历过)
                auto [a, b] = q.front();
                q.pop();
                for (int j = 0; j < 4; j++)
                {
                    int x = a + dx[j], y = b + dy[j];
                    if (x >= 0 && x < m && y >= 0 && y < n && maze[x][y] == '.' && !vis[x][y])
                    {
                        q.push({ x,y });
                        vis[x][y] = true;
                        //还要判断一下是否已经入到了边界结点，如果将边界结点入进来就表明找到了
                        if ((x == 0) || (x == m - 1) || (y == 0) || (y == n - 1))
                        {
                            return ret;
                        }

                    }
                }
            }

        }
        return -1;
    }
};