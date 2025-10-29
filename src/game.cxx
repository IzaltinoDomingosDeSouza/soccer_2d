module;

#include <SFML/Graphics.hpp>

export module Game;

import GameApplication;
import SoccerField;
import Ball;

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
    m_field.init({800,500});
    auto mark = m_field.get_field_middle_mark();
    m_ball.init(mark);
  }
  void update(float deltaTime) override
  {
    m_ball.update(deltaTime);
  }
  void draw() override
  {
    m_window.clear(sf::Color::Black);
    
    m_field.draw(m_window);
    m_ball.draw(m_window);
    
    m_window.display();
  }
  void shutdown() override
  {
    m_field.shutdown();
    m_ball.shutdown();
  }
private:
  sf::RenderWindow m_window;
  SoccerField m_field;
  Ball m_ball;
};
