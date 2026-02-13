#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>

extern sf::Font font;
extern int insect;
extern int movesCount;

struct SidebarItem
{
public:
	float m_width = 100.0f;
	int m_insect,m_count=0;
	bool m_color;
	sf::RectangleShape image;
	sf::Text text;
	SidebarItem(bool color, int insect, int insectCount, sf::Texture* texture, float width);
	void Resize(float width);
	void Clicked(sf::RenderWindow& window);
	void Draw(sf::RenderWindow& window);
};


struct Sidebar
{
public:
	float sidebarWidth;
	bool currColor = 0;
	sf::RectangleShape background;
	std::vector<SidebarItem>items;
	sf::View view;
	Sidebar(sf::RenderWindow& window, float sidebarWidth);
	void Resize(sf::RenderWindow& window);
	void clampView(const sf::Vector2f& contentSize);
	void Scroll(float offsetY);
	void Shift(bool color);
	void Move(float offsetX, float offsetY);
	void addItem(bool color, int insect, int insectCount, sf::Texture* texture);
	void ItemClicked(sf::RenderWindow& window);
	void SubstractItem(int i);
	void SetItem(int i,int value);
	void Draw(sf::RenderWindow& window);
	sf::View& getView() { return view; }

};
