// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	srand(time(0));

	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);

	vector<Vector2f> vertices;
	vector<Vector2f> points;

	sf::Font font;
	if (!font.loadFromFile("arial.ttf"))
	{
		// error...
		cout << "Error" << endl;
		return 1;
	}

	sf::Text text;
	text.setFont(font);
	text.setString("Click any 3 points to make the triangle's vertices (0/3)");

	Text instructions;
	instructions.setFont(font);
	instructions.setCharacterSize(36);
	instructions.setFillColor(Color::White);
	instructions.setPosition(20, 20);

	RectangleShape pointShape(Vector2f(2, 2));
	pointShape.setFillColor(Color::White);

	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
			{
				// Quit the game when the window is closed
				window.close();
			}
			if (event.type == sf::Event::MouseButtonPressed)
			{
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					std::cout << "the left button was pressed" << std::endl;
					std::cout << "mouse x: " << event.mouseButton.x << std::endl;
					std::cout << "mouse y: " << event.mouseButton.y << std::endl;

					if (vertices.size() < 3)
					{
						vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
					}
					else if (points.size() == 0)
					{
						///fourth click
						///push back to points vector
						points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
					}
				}
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		/*
		****************************************
		Update
		****************************************
		*/

		if (points.size() > 0)
		{
			///generate more point(s)
			///select random vertex
			///calculate midpoint between random vertex and the last point in the vector
			///push back the newly generated coord.
			for (int i = 0; i < 100; i++)
			{
				int r = rand() % 3;
				Vector2f last = points.back();
				Vector2f midpoint((last.x + vertices[r].x) / 2.0f,
					(last.y + vertices[r].y) / 2.0f);
				points.push_back(midpoint);
			}
		}

		// Update the instructions based on how far along the user is
		if (vertices.size() < 3)
		{
			instructions.setString("Click any 3 points to make the triangle's vertices ("
				+ to_string(vertices.size()) + "/3)");
		}
		else if (points.size() == 0)
		{
			instructions.setString("Now click a 4th point to start the algorithm");
		}
		else
		{
			instructions.setString("Press Escape to quit");
		}

		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();
		for (size_t i = 0; i < vertices.size(); i++)
		{
			RectangleShape rect(Vector2f(10, 10));
			rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
			rect.setFillColor(Color::Blue);
			window.draw(rect);
		}
		///TODO:  Draw points
		for (size_t i = 0; i < points.size(); i++)
		{
			pointShape.setPosition(points[i]);
			window.draw(pointShape);
		}
		window.draw(instructions);
		window.display();
	}

	return 0;
}