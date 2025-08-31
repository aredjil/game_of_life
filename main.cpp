#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>

const int windowSize = 1000;
const int cellSize = 2;
const int rows = windowSize / cellSize;
const int cols = windowSize / cellSize;

using Grid = std::vector<std::vector<bool>>;

int countAliveNeighbors(const Grid &grid, int x, int y)
{
    int count = 0;
    for (int dx = -1; dx <= 1; ++dx)
    {
        for (int dy = -1; dy <= 1; ++dy)
        {
            if (dx == 0 && dy == 0)
                continue;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < rows && ny >= 0 && ny < cols)
            {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}

Grid updateGrid(const Grid &grid)
{
    Grid newGrid = grid;
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            int neighbors = countAliveNeighbors(grid, i, j);
            if (grid[i][j])
                newGrid[i][j] = (neighbors == 2 || neighbors == 3);
            else
                newGrid[i][j] = (neighbors == 3);
        }
    }
    return newGrid;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(windowSize, windowSize), "Game Of Life");
    window.setFramerateLimit(10); // Limit update rate

    // Initialize grid with random state
    Grid grid(rows, std::vector<bool>(cols, false));
    std::srand(std::time(nullptr));
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            grid[i][j] = rand() % 2;
        }
    }

    sf::Font font; // Loading the font to viuslize the current step of the simulation
    font.loadFromFile("./arial/ARIAL.TTF");
    sf::Text text(" ", font, 15.0f); // text, font, size
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.width / 2.f, bounds.height); // center horizontally
    text.setPosition(window.getSize().x / 2.f, 10);    // upper middle
    text.setFillColor(sf::Color::Cyan);
    int count{0};

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {

            switch (event.type)
            {
            case sf::Event::Closed:
                window.close();
                break;

            case sf::Event::KeyPressed:
            {
                if (event.key.code == sf::Keyboard::S)
                {
                    sf::Texture texture;
                    texture.create(window.getSize().x, window.getSize().y);
                    texture.update(window);

                    sf::Image screenshot = texture.copyToImage();
                    screenshot.saveToFile("screenshot_" + std::to_string(count) + ".png");
                    std::cout << "Screenshot saved!\n";
                }
                break;
            }

            default:
                break;
            }
        }

        text.setString("Steps: " + std::to_string(count));
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.width / 2.f, bounds.height);
        text.setPosition(windowSize / 2.f, 30);
        window.clear(sf::Color::Black);
        // Draw text
        // Draw cells
        sf::RectangleShape cell(sf::Vector2f(cellSize - 1, cellSize - 1));
        cell.setFillColor(sf::Color::White);
        for (int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < cols; ++j)
            {
                if (grid[i][j])
                {
                    cell.setPosition(j * cellSize, i * cellSize);
                    window.draw(cell);
                }
            }
        }

        window.draw(text);
        window.display();
        grid = updateGrid(grid);
        count++;
    }

    return 0;
}
