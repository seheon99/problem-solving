#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct App {
    int x = 0;
    int y = 0;
    int size = 0;
};

vector<vector<int>> solution(vector<vector<int>> board, vector<vector<int>> commands) {
    int height = board.size();
    int width = board[0].size();
    int n_apps = 0;

    vector<App> apps(101);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int id = board[y][x];

            if (id == 0 || apps[id].size != 0)
                continue;

            int size = 0;

            while (x + size < width && board[y][x + size] == id)
                size++;

            apps[id] = { x, y, size };
            n_apps = max(n_apps, id);
        }
    }

    for (auto& command : commands) {
        int id = command[0];
        int arrow = command[1];

        bool horizontal = (arrow == 1 || arrow == 3);
        bool reverse = (arrow == 3 || arrow == 4);

        int L = horizontal ? width : height;

        vector<int> pos(n_apps + 1);
        vector<int> cross(n_apps + 1);
        vector<int> order;

        for (int i = 1; i <= n_apps; i++) {
            int p = horizontal ? apps[i].x : apps[i].y;

            pos[i] = reverse ? L - apps[i].size - p : p;
            cross[i] = horizontal ? apps[i].y : apps[i].x;

            order.push_back(i);
        }

        
        stable_sort(order.begin(), order.end(),
            [&](int a, int b) {
                return pos[a] < pos[b];
            });

        vector<int> moving = {id};


        while (!moving.empty()) {
            vector<bool> wrapped(n_apps + 1, false);
            vector<bool> pushed(n_apps + 1, false);

    
            for (int a : moving) {
                pos[a]++;

        
                if (pos[a] + apps[a].size > L) {
                    pos[a] = 0;
                    wrapped[a] = true;
                }
            }

    
            stable_partition(order.begin(), order.end(),
                [&](int a) {
                    return wrapped[a];
                });

            moving.clear();

    
            for (int i = 0; i < n_apps; i++) {
                for (int j = i + 1; j < n_apps; j++) {
                    int a = order[i];
                    int b = order[j];

                    if (pushed[b])
                        continue;

                    int sa = apps[a].size;
                    int sb = apps[b].size;

            
                    bool overlap =
                        pos[a] < pos[b] + sb &&
                        pos[b] < pos[a] + sa &&
                        cross[a] < cross[b] + sb &&
                        cross[b] < cross[a] + sa;

                    if (overlap) {
                        pushed[b] = true;
                        moving.push_back(b);
                    }
                }
            }
        }


        for (int i = 1; i <= n_apps; i++) {
            int p = reverse
                ? L - apps[i].size - pos[i]
                : pos[i];

            if (horizontal)
                apps[i].x = p;
            else
                apps[i].y = p;
        }
    }

    vector<vector<int>> answer(height, vector<int>(width, 0));

    for (int i = 1; i <= n_apps; i++) {
        App app = apps[i];
        for (int y = app.y; y < app.y + app.size; y++) {
            for (int x = app.x; x < app.x + app.size; x++) {
                answer[y][x] = i;
            }
        }
    }

    return answer;
}
