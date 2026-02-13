#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <functional>

struct Button {
	bool mode = 0;
	bool* flag = false;
	bool wasPressed = false;
	float x=0.f, y=0.f;
	sf::RectangleShape rect;
	sf::Text text;
	Button();
	Button(float x, float y, float sX, float sY, sf::Color color);
	Button::Button(const Button& otherB, std::string str);
	void setPosition(float x,float y);
	void setSize(float x,float y);
	sf::Vector2f getSize();
	void setTexture(sf::Texture* texture);
	void setColor(sf::Color color);
	void setText(std::string str, sf::Font &font, float size);
	bool hovering(sf::RenderWindow& window,sf::View view);
	bool clicked(sf::RenderWindow& window,sf::View view);
	void setToggle(bool* toggle);

	void Draw(sf::RenderWindow& window,sf::View view);
};