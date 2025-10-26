module;

#include <SFML/Graphics.hpp>

export module Game;

import GameApplication;
import SoccerField;

export class Game final : public GameApplication
{
public:
  Game() = default;
  ~Game() = default;
  
  void run() override
  {
    m_window.create(sf::VideoMode({800, 500}), "Soccer 2d");
  
    init();
  
    sf::Clock clock;
    while(m_window.isOpen())
    {
      float deltaTime = clock.restart().asSeconds();
      
      while(const std::optional event = m_window.pollEvent())
      {
        if(event->is<sf::Event::Closed>())
        {
            m_window.close();
        }
      }
      
      update(deltaTime);
      
      draw();
    }
    
    shutdown();
  }
  
private:
  void init() override
  {
    field.init({800,500});
    
  }
  void update(float deltaTime) override
  {

  }
  void draw() override
  {
    m_window.clear(sf::Color::Black);
    
    field.draw(m_window);
    
    m_window.display();
  }
  void shutdown() override
  {
    field.shutdown();
  }
private:
  sf::RenderWindow m_window;
  SoccerField field;
};
