#include "Button.h"
#include <functional>

Button::Button() :x(200.f),y(100.f) {
	rect.setSize({ 200.0f,100.f });
	rect.setPosition({ 0.0f,0.0f });
	rect.setFillColor({ sf::Color::Blue });
}
Button::Button(float x,float y,float sX,float sY,sf::Color color) :x(x),y(y) {
	rect.setPosition({ x, y });
	rect.setSize({ sX, sY });
	rect.setFillColor(color);
}
Button::Button(const Button& otherB,std::string str) 
	:x(otherB.rect.getPosition().x), y(otherB.rect.getPosition().y){
	rect.setPosition({ otherB.rect.getPosition()});
	rect.setSize({ otherB.rect.getSize()});
	rect.setFillColor(otherB.rect.getFillColor());
	text.setString(str);
	text.setCharacterSize(otherB.text.getCharacterSize());
	text.setFillColor(sf::Color::Black);
	text.setFont(*otherB.text.getFont());
	sf::FloatRect bounds = text.getLocalBounds();

	text.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
	sf::Vector2f rectCenter = rect.getPosition() + rect.getSize() / 2.f;
	text.setPosition(rectCenter);
}
void Button::setPosition(float x,float y){
	rect.setPosition(x, y);
	sf::FloatRect bounds = text.getLocalBounds();

	text.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
	sf::Vector2f rectCenter = rect.getPosition() + rect.getSize() / 2.f;
	text.setPosition(rectCenter);
}
void Button::setSize(float sX, float sY) {
	rect.setSize({ sX, sY });
}
sf::Vector2f Button::getSize() {
	return {x, y };
}
void Button::setColor(sf::Color color) {
	rect.setFillColor(color);
}
void Button::setTexture(sf::Texture* texture) {
	rect.setTexture(texture);
}
void Button::setText(std::string str,sf::Font& font,float size) {
	text.setString(str);
	text.setCharacterSize(size);
	text.setFillColor(sf::Color::Black);
	text.setFont(font);
	sf::FloatRect bounds = text.getLocalBounds();

	text.setOrigin(bounds.left + bounds.width / 2.f,bounds.top + bounds.height / 2.f);
	sf::Vector2f rectCenter = rect.getPosition() + rect.getSize() / 2.f;
	text.setPosition(rectCenter);
}
bool Button::hovering(sf::RenderWindow& window,sf::View view) {
	sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
	sf::Vector2f mouseWorld = window.mapPixelToCoords(mousePixel, view);
	return rect.getGlobalBounds().contains(mouseWorld);
}
bool Button::clicked(sf::RenderWindow& window,sf::View view) {
	bool isPressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	if (hovering(window,view) && isPressed) {
		return true;
	}
	return false;
}
void Button::setToggle(bool* toggle) {
	flag = toggle;
	mode = 1;
}
void Button::Draw(sf::RenderWindow& window,sf::View view) {
	bool isPressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	//if (isPressed) {
	//	wasPressed = true;
	//}
	if (hovering(window,view) && wasPressed && !isPressed) {
		if(mode == 1){
			(*flag) = !(*flag);
		}
		wasPressed = false;
	}
	window.draw(rect);
	window.draw(text);
}