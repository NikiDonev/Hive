#include "Sidebar.h"

SidebarItem::SidebarItem(bool color, int insect, int insectCount, sf::Texture* texture, float width)
	: m_width(width), m_insect(insect), m_color(color), m_count(insectCount) {
	image.setTexture(texture);
	image.setSize({ m_width,m_width });
	image.setPosition({ m_width * m_color,0.0f + m_width * m_insect });

	text.setFont(font);
	text.setCharacterSize(30.0f);
	text.setColor(sf::Color::Black);
	text.setString(std::to_string(m_count));
	text.setPosition({ m_width * m_color + m_width * 0.75f,0.75f * m_width + m_width * m_insect });
}
void SidebarItem::Resize(float width) {
	m_width = width;
	image.setSize({ m_width, m_width });
	image.setPosition({ m_width * m_color,0.0f + m_width * m_insect });
	text.setPosition({ m_width * m_color + m_width * 0.75f,0.75f * m_width + m_width * m_insect });
}
void SidebarItem::Clicked(sf::RenderWindow& window) {
	sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
	if (image.getGlobalBounds().contains(mousePos)) {
		if (movesCount < 3 && m_insect == 0) return;
		insect = m_insect;
	}
}
void SidebarItem::Draw(sf::RenderWindow& window) {
	if (m_insect == insect) {
		image.setOutlineColor(sf::Color::Red);
		image.setOutlineThickness(-5.0f);
	}
	else {
		image.setOutlineThickness(0.0f);
	}
	window.draw(image);
	window.draw(text);
}


Sidebar::Sidebar(sf::RenderWindow& window, float sidebarWidth) :sidebarWidth(sidebarWidth) {
	view.setViewport({ 1.f - sidebarWidth,0.f,sidebarWidth,1.f });
	Resize(window);
	background.setFillColor(sf::Color::White);
	background.setPosition(0.0f, 0.0f);
	background.setSize({ view.getSize().x * 2.f,view.getSize().y * 2.f });
}
void Sidebar::Resize(sf::RenderWindow& window) {
	sf::Vector2u ws = window.getSize();
	float sidebarPixelWidth = ws.x * (sidebarWidth);
	float sidebarPixelHeight = (float)ws.y;
	view.setSize(sidebarPixelWidth, sidebarPixelHeight);
	view.setCenter(sidebarPixelWidth / 2.f, sidebarPixelHeight / 2.f);
	background.setSize({ sidebarPixelWidth * 2.f,view.getSize().x * items.size() / 2.f });
	for (int i = 0; i < items.size(); i++) {
		items[i].Resize(background.getSize().x / 2.f);
	}
	if (currColor == 1) {
		view.move({ background.getSize().x / 2.f,0.f });
	}
}
void Sidebar::clampView(const sf::Vector2f& contentSize)
{
	sf::Vector2f center = view.getCenter();
	sf::Vector2f size = view.getSize();

	float halfW = size.x * 0.5f;
	float halfH = size.y * 0.5f;
	// If content is bigger than view, clamp; otherwise center on content
	if (contentSize.x > size.x)
		center.x = std::clamp(center.x, halfW, contentSize.x - halfW);
	else
		center.x = contentSize.x * 0.5f;
	if (contentSize.y > size.y)
		center.y = std::clamp(center.y, halfH, contentSize.y - halfH);
	else
		center.y = contentSize.y * 0.5f;
	view.setCenter(center);
}
void Sidebar::Scroll(float offsetY) {
	view.move({ 0.f,offsetY });
	clampView(background.getSize());
}
void Sidebar::Shift(bool color) {
	if (color != currColor) {
		float shiftX = background.getSize().x / 2.f;
		view.move({ shiftX - 2 * shiftX * currColor,0.f });
		currColor = color;
	}
}
void Sidebar::Move(float offsetX, float offsetY) {
	view.move({ offsetX,offsetY });
}
void Sidebar::addItem(bool color, int insect, int insectCount, sf::Texture* texture) {
	items.push_back(SidebarItem(color, insect, insectCount, texture, background.getSize().x / 2.f));
	background.setSize({ view.getSize().x * 2.f,view.getSize().x * items.size() / 2.f });
}
void Sidebar::ItemClicked(sf::RenderWindow& window) {
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
		for (int i = 0; i < 8; i++) {
			items[currColor * 8 + i].Clicked(window);
		}
	}
}
void Sidebar::SubstractItem(int i) {
	int itemCount = --items[i].m_count;
	items[i].text.setString(std::to_string(itemCount));
}
void Sidebar::SetItem(int i,int value) {
	items[i].text.setString(std::to_string(value));
}
void Sidebar::Draw(sf::RenderWindow& window) {

	sf::View prev = window.getView();
	window.setView(view);
	ItemClicked(window);
	window.draw(background);
	for (int i = 0; i < items.size(); i++) {
		items[i].Draw(window);
	}
	window.setView(prev);
}