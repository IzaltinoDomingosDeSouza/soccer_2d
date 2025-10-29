module;

#include <SFML/Graphics.hpp>
#include <print>

export module Ball;

export class Ball
{
public:
  Ball() : m_sprite{m_texture} {}
  void init(const sf::Vector2f & position)
  {
    if(!m_texture.loadFromFile("../assets/ball_soccer1.png"))
    {
        //TODO ERROR HANLE
        std::println("ERROR: Failed to load ball_soccer1.png!");
        return;
    }
   
    m_position = position;
    m_sprite.setTexture(m_texture,true);
    m_sprite.setPosition(m_position);
    
    m_velocity = sf::Vector2f{0.f,0.f};
  }
  void update(float deltaTime)
  {
    m_position += (m_velocity * deltaTime);
    m_sprite.setPosition(m_position);
  }
  void draw(sf::RenderWindow & window)
  {
    window.draw(m_sprite);
  }
  void shutdown()
  {
  
  }
private:
  sf::Texture m_texture;
  sf::Sprite  m_sprite;
  
  sf::Vector2f m_position;
  sf::Vector2f m_velocity;
};
