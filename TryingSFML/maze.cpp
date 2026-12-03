// TryingSFML.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include<queue>
#include <vector>
#include <utility>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

int main()
{
    constexpr float windowSize = 1000.f;
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "Maze Grid");
    constexpr float cellSize = 20.f;
    constexpr float wallThickness = 3.f;
    constexpr int gridSize = 40;
    constexpr float gridSizeInPixels = gridSize * cellSize;
    constexpr float gridOffset = (windowSize - gridSizeInPixels) / 2.f;
    sf::RectangleShape line;
    line.setFillColor(sf::Color::Magenta);
    sf::RectangleShape pathCell({ cellSize, cellSize });
    pathCell.setFillColor(sf::Color::Green);

    bool verticalWalls[gridSize + 1][gridSize]{};
    bool horizontalWalls[gridSize + 1][gridSize]{};


    for (int i = 0; i <= gridSize; ++i)
    {
        for (int j = 0; j < gridSize; ++j)
        {
            verticalWalls[i][j] = true;
            horizontalWalls[i][j] = true;
        }
    }

    auto removeVerticalWall = [&](int y, int x)
        {
            if (x >= 1 && x < gridSize &&
                y >= 0 && y < gridSize)
            {
                verticalWalls[x][y] = false;
            }
        };

    auto removeHorizontalWall = [&](int y, int x)
        {
            if (y >= 1 && y < gridSize &&
                x >= 0 && x < gridSize)
            {
                horizontalWalls[y][x] = false;
            }
        };

    verticalWalls[0][0] = true;
    verticalWalls[gridSize][gridSize - 1] = true;

    sf::Font font;
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf"))
        return 1;

    sf::Text startText(font, "Start", 26);
    startText.setFillColor(sf::Color::Green);
    startText.setPosition({ gridOffset - 70.f, gridOffset });

    sf::Text endText(font, "End", 26);
    endText.setFillColor(sf::Color::Red);
    endText.setPosition({ gridOffset + gridSizeInPixels + 15.f,
                          gridOffset + (gridSize - 1) * cellSize });

    srand(static_cast<unsigned int>(time(nullptr)));

    vector<pair<int, int>> cell_list;
    vector<pair<int, int>> horizontalWalls_list;
    vector<pair<int, int>> verticalWalls_list;

    int in = rand() % (gridSize - 2) + 1;
    cell_list.push_back({ in,in });

    horizontalWalls_list.push_back({ in,in });
    horizontalWalls_list.push_back({ in + 1,in });

    verticalWalls_list.push_back({ in,in });
    verticalWalls_list.push_back({ in,in + 1 });


    while (cell_list.size() < gridSize * gridSize) {



        int num = rand() % 2 + 1;

        if (num == 1) {
            //for all the horizontal walls:
            if (!horizontalWalls_list.empty()) {
                int index = rand() % horizontalWalls_list.size();
                pair<int, int> randomWall = horizontalWalls_list[index];
                int r, c;
                r = randomWall.first;
                c = randomWall.second;

                if (find(cell_list.begin(), cell_list.end(), make_pair(r, c)) != cell_list.end() && find(cell_list.begin(), cell_list.end(), make_pair(r - 1, c)) != cell_list.end()) {
                    //both exist and will skip the iteration    
                    swap(horizontalWalls_list[index], horizontalWalls_list.back());
                    horizontalWalls_list.pop_back();
                    continue;
                }
                else if ((find(cell_list.begin(), cell_list.end(), make_pair(r, c)) != cell_list.end()) && !(find(cell_list.begin(), cell_list.end(), make_pair(r - 1, c)) != cell_list.end())) {
                    //only one exist and insert r-1,c cell                    
                    cell_list.push_back({ r - 1,c });
                    if (c > 0)
                        verticalWalls_list.push_back({ r - 1,c });
                    if (c < gridSize - 1)
                        verticalWalls_list.push_back({ r - 1,c + 1 });
                    if (r - 1 > 0)
                        horizontalWalls_list.push_back({ r - 1,c });
                    //horizontalWalls_list.push_back({in+1,c});
                    removeHorizontalWall(r, c);
                    swap(horizontalWalls_list[index], horizontalWalls_list.back());
                    horizontalWalls_list.pop_back();


                }
                else if (!(find(cell_list.begin(), cell_list.end(), make_pair(r, c)) != cell_list.end()) && (find(cell_list.begin(), cell_list.end(), make_pair(r - 1, c)) != cell_list.end())) {
                    //only one exist and insert r,c cell
                    cell_list.push_back({ r,c });
                    if (c > 0)
                        verticalWalls_list.push_back({ r,c });
                    if (c < gridSize - 1)
                        verticalWalls_list.push_back({ r,c + 1 });
                    //horizontalWalls_list.push_back({r,c});
                    if (r < gridSize - 1)
                        horizontalWalls_list.push_back({ r + 1,c });
                    removeHorizontalWall(r, c);
                    swap(horizontalWalls_list[index], horizontalWalls_list.back());
                    horizontalWalls_list.pop_back();
                }
                else {
                    swap(horizontalWalls_list[index], horizontalWalls_list.back());
                    horizontalWalls_list.pop_back();
                    continue;
                }


            }
        }
        else {
            //for vertical walls:
            if (!verticalWalls_list.empty()) {
                int index = rand() % verticalWalls_list.size();
                pair<int, int> randomWall = verticalWalls_list[index];
                int r, c;
                r = randomWall.first;
                c = randomWall.second;

                if (find(cell_list.begin(), cell_list.end(), make_pair(r, c)) != cell_list.end() && find(cell_list.begin(), cell_list.end(), make_pair(r, c - 1)) != cell_list.end()) {
                    //both exist and will skip the iteration 
                    swap(verticalWalls_list[index], verticalWalls_list.back());
                    verticalWalls_list.pop_back();
                    continue;
                }
                else if ((find(cell_list.begin(), cell_list.end(), make_pair(r, c)) != cell_list.end()) && !(find(cell_list.begin(), cell_list.end(), make_pair(r, c - 1)) != cell_list.end())) {
                    //only one exist and insert r,c-1 cell                    
                    cell_list.push_back({ r,c - 1 });
                    if (r > 0)
                        horizontalWalls_list.push_back({ r,c - 1 });
                    if (r < gridSize - 1)
                        horizontalWalls_list.push_back({ r + 1,c - 1 });
                    if (c - 1 > 0)
                        verticalWalls_list.push_back({ r,c - 1 });
                    //verticalWalls_list.push_back({r,c-1+1});
                    removeVerticalWall(r, c);
                    swap(verticalWalls_list[index], verticalWalls_list.back());
                    verticalWalls_list.pop_back();


                }
                else if (!(find(cell_list.begin(), cell_list.end(), make_pair(r, c)) != cell_list.end()) && (find(cell_list.begin(), cell_list.end(), make_pair(r, c - 1)) != cell_list.end())) {
                    //only one exist and insert r,c cell
                    cell_list.push_back({ r,c });
                    if (r > 0)
                        horizontalWalls_list.push_back({ r,c });
                    if (r < gridSize - 1)
                        horizontalWalls_list.push_back({ r + 1,c });
                    //verticalWalls_list.push_back({r,c});
                    if (c < gridSize - 1)
                        verticalWalls_list.push_back({ r,c + 1 });
                    removeVerticalWall(r, c);
                    swap(verticalWalls_list[index], verticalWalls_list.back());
                    verticalWalls_list.pop_back();

                }
                else {
                    swap(verticalWalls_list[index], verticalWalls_list.back());
                    verticalWalls_list.pop_back();
                    continue;
                }


            }
            if (horizontalWalls_list.empty() &&
                verticalWalls_list.empty()) {
                break;
            }

        }



    }
    cout << "Cells generated: " << cell_list.size()
        << " / " << gridSize * gridSize << '\n';



    queue<pair<int, int>> q;
    bool visited[gridSize][gridSize]{};
    pair<int, int> parent[gridSize][gridSize];

    q.push({ 0,0 });
    visited[0][0] = true;
    parent[0][0] = { 0,0 };

    pair<int, int> goal = { gridSize - 1,gridSize - 1 };
    pair<int, int> start = { 0,0 };



    int r = 0, c = 0;

    while (!q.empty()) {

        auto current = q.front();
        q.pop();
        r = current.first;
        c = current.second;

        if (current == goal) {
            break;
        }

        //left vertical
        if (verticalWalls[c][r] == false && visited[r][c - 1] == false) {
            q.push({ r,c - 1 });
            visited[r][c - 1] = true;
            parent[r][c - 1] = current;
        }
        //right vertical
        if (verticalWalls[c + 1][r] == false && visited[r][c + 1] == false) {
            q.push({ r,c + 1 });
            visited[r][c + 1] = true;
            parent[r][c + 1] = current;
        }
        //top horizontal
        if (horizontalWalls[r][c] == false && visited[r - 1][c] == false) {
            q.push({ r - 1,c });
            visited[r - 1][c] = true;
            parent[r - 1][c] = current;
        }
        //bottom horizontal
        if (horizontalWalls[r + 1][c] == false && visited[r + 1][c] == false) {
            q.push({ r + 1,c });
            visited[r + 1][c] = true;
            parent[r + 1][c] = current;
        }
    }

    vector<pair<int, int>> path;
    path.push_back({ gridSize - 1,gridSize - 1 });
    pair<int, int> newC = { gridSize - 1,gridSize - 1 };

    while (newC != start)
    {
        newC = parent[newC.first][newC.second];
        path.push_back({ newC.first,newC.second });
    }


    while (window.isOpen())
    {
         while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

        }

        window.clear(sf::Color::White);

        for (int i = 0; i <= gridSize; ++i)
        {
            for (int j = 0; j < gridSize; ++j)
            {
                if (verticalWalls[i][j])
                {
                    line.setPosition({ gridOffset + i * cellSize - wallThickness / 2.f,
                                       gridOffset + j * cellSize });
                    line.setSize({ wallThickness, cellSize });
                    window.draw(line);
                }

                if (horizontalWalls[i][j])
                {
                    line.setPosition({ gridOffset + j * cellSize,
                                       gridOffset + i * cellSize - wallThickness / 2.f });
                    line.setSize({ cellSize, wallThickness });
                    window.draw(line);
                }
            }
        }

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
		{
			for (const auto& cell : path)
			{
				pathCell.setPosition({ gridOffset + cell.second * cellSize,
									   gridOffset + cell.first * cellSize });
				window.draw(pathCell);
			}
		}

        window.draw(pathCell);
    



        //removing walls of the cell (r,c)
        //removeHorizontalWall(r, c);
        //removeHorizontalWall(r+1, c);
        //removeVerticalWall(c, r);
        //removeVerticalWall(c+1, r);  


        window.draw(startText);
        window.draw(endText);

        window.display();


    }
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
