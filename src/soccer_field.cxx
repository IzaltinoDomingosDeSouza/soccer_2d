module;

#include <SFML/Graphics.hpp>

#include <vector>
#include <memory>
#include <cmath>

export module SoccerField;

import RectangleCollision;

export enum class FieldSide
{
  UNKNOWN,
  LEFT,
  RIGHT
};
export class SoccerField
{
public:
  void init(const sf::Vector2u & size)
  {
    
    const int stripes_width = 50;
    const int stripes_count = static_cast<int>(std::ceil(static_cast<float>(size.x) / static_cast<float>(stripes_width)));

    m_stripes_pattern.reserve(stripes_count);
    for(int count = 0; count < stripes_count; ++count)
    {
        auto stripe_ptr = std::make_unique<sf::RectangleShape>();
        
        stripe_ptr->setSize(sf::Vector2f(stripes_width,size.y));
        stripe_ptr->setPosition(sf::Vector2f(count * stripes_width,0.f));
        
        if(count % 2 == 0)
        {
            stripe_ptr->setFillColor(DARK_COLOR);
        }else
        {
            stripe_ptr->setFillColor(LIGHT_COLOR);
        }
        m_stripes_pattern.push_back(std::move(stripe_ptr));
    }
    constexpr float line_size = 1.5;
    
    m_left_line.setSize(sf::Vector2f(line_size,size.y));
    m_left_line.setPosition(sf::Vector2f(0,0));
    m_left_line.setFillColor(sf::Color::White);
    
    m_top_line.setSize(sf::Vector2f(size.x, line_size));
    m_top_line.setPosition(sf::Vector2f(0,0));
    m_top_line.setFillColor(sf::Color::White);
    
    m_bottom_line.setSize(sf::Vector2f(size.x, line_size));
    m_bottom_line.setPosition(sf::Vector2f(0,size.y - line_size));
    m_bottom_line.setFillColor(sf::Color::White);
    
    m_right_line.setSize(sf::Vector2f(line_size,size.y));
    m_right_line.setPosition(sf::Vector2f(size.x - line_size,0));
    m_right_line.setFillColor(sf::Color::White);
    
    m_middle_line.setSize(sf::Vector2f(line_size, size.y));
    m_middle_line.setPosition(sf::Vector2f((size.x-line_size)/2,0));
    m_middle_line.setFillColor(sf::Color::White);
    
    const float magic_radius = (9.15f / 68.f) * size.x;
    m_middle_circle.setRadius(magic_radius);
    m_middle_circle.setPosition(sf::Vector2f((size.x/2) - magic_radius,(size.y/2) - magic_radius));
    m_middle_circle.setOutlineThickness(1.f);
    m_middle_circle.setOutlineColor(sf::Color::White);
    m_middle_circle.setFillColor(sf::Color::Transparent);
    
    const float magic_radius_corner_arc = (0.915f / 68.f) * size.x;
    m_left_top_corner_arc.setRadius(magic_radius_corner_arc);
    m_left_top_corner_arc.setPosition(sf::Vector2f(0.f - magic_radius_corner_arc, 0.f - magic_radius_corner_arc));
    m_left_top_corner_arc.setFillColor(sf::Color::Transparent);
    m_left_top_corner_arc.setOutlineColor(sf::Color::White);
    m_left_top_corner_arc.setOutlineThickness(2.0f);
    m_left_top_corner_arc.setPointCount(50);
    
    m_right_top_corner_arc.setRadius(magic_radius_corner_arc);
    m_right_top_corner_arc.setPosition(sf::Vector2f(size.x - magic_radius_corner_arc, 0.f - magic_radius_corner_arc));
    m_right_top_corner_arc.setFillColor(sf::Color::Transparent);
    m_right_top_corner_arc.setOutlineColor(sf::Color::White);
    m_right_top_corner_arc.setOutlineThickness(2.0f);
    m_right_top_corner_arc.setPointCount(50);
    
    
    m_left_bottom_corner_arc.setRadius(magic_radius_corner_arc);
    m_left_bottom_corner_arc.setPosition(sf::Vector2f(0.f - magic_radius_corner_arc, size.y - magic_radius_corner_arc));
    m_left_bottom_corner_arc.setFillColor(sf::Color::Transparent);
    m_left_bottom_corner_arc.setOutlineColor(sf::Color::White);
    m_left_bottom_corner_arc.setOutlineThickness(2.0f);
    m_left_bottom_corner_arc.setPointCount(50);
    
    m_right_bottom_corner_arc.setRadius(magic_radius_corner_arc);
    m_right_bottom_corner_arc.setPosition(sf::Vector2f(size.x - magic_radius_corner_arc, size.y - magic_radius_corner_arc));
    m_right_bottom_corner_arc.setFillColor(sf::Color::Transparent);
    m_right_bottom_corner_arc.setOutlineColor(sf::Color::White);
    m_right_bottom_corner_arc.setOutlineThickness(2.0f);
    m_right_bottom_corner_arc.setPointCount(50);
    
    const float goal_area_width  = 0.05f * size.x;
    const float goal_area_height = 0.3f  * size.y;
    m_left_goal_area.setSize(sf::Vector2f(goal_area_width, goal_area_height));
    m_left_goal_area.setPosition(sf::Vector2f(line_size,(size.y-goal_area_height)/2));
    m_left_goal_area.setOutlineThickness(line_size);
    m_left_goal_area.setOutlineColor(sf::Color::White);
    m_left_goal_area.setFillColor(sf::Color::Transparent);
    
    m_right_goal_area.setSize(sf::Vector2f(goal_area_width, goal_area_height));
    m_right_goal_area.setPosition(sf::Vector2f(size.x - (goal_area_width + line_size),(size.y-goal_area_height)/2));
    m_right_goal_area.setOutlineThickness(line_size);
    m_right_goal_area.setOutlineColor(sf::Color::White);
    m_right_goal_area.setFillColor(sf::Color::Transparent);
    
    
    const float penalty_area_width  = 2.f * goal_area_width;
    const float penalty_area_height = 2.f * goal_area_height;
    m_left_penalty_area.setSize(sf::Vector2f(penalty_area_width, penalty_area_height));
    m_left_penalty_area.setPosition(sf::Vector2f(line_size,(size.y-penalty_area_height)/2));
    m_left_penalty_area.setOutlineThickness(line_size);
    m_left_penalty_area.setOutlineColor(sf::Color::White);
    m_left_penalty_area.setFillColor(sf::Color::Transparent);
    
    m_right_penalty_area.setSize(sf::Vector2f(penalty_area_width, penalty_area_height));
    m_right_penalty_area.setPosition(sf::Vector2f(size.x - (penalty_area_width + line_size),(size.y-penalty_area_height)/2));
    m_right_penalty_area.setOutlineThickness(line_size);
    m_right_penalty_area.setOutlineColor(sf::Color::White);
    m_right_penalty_area.setFillColor(sf::Color::Transparent);
    
    
    //USED FOR DEBUG AND TO GET PLAYER POSITION FOR PENALTY
    m_left_penalty_mark.setSize(sf::Vector2f(m_mark_size,m_mark_size));
    m_left_penalty_mark.setPosition(sf::Vector2f(penalty_area_width + line_size,(size.y-m_mark_size)/2));
    m_left_penalty_mark.setFillColor(sf::Color::White);
    
    m_right_penalty_mark.setSize(sf::Vector2f(m_mark_size,m_mark_size));
    m_right_penalty_mark.setPosition(sf::Vector2f(size.x - (penalty_area_width + line_size + m_mark_size),(size.y-m_mark_size)/2));
    m_right_penalty_mark.setFillColor(sf::Color::White);
    
    
    m_field_middle_mark.setSize(sf::Vector2f(m_mark_size,m_mark_size));
    m_field_middle_mark.setPosition(sf::Vector2f((size.x-m_mark_size)/2,(size.y-m_mark_size)/2));
    m_field_middle_mark.setFillColor(sf::Color::White);
  }
  void draw(sf::RenderWindow & window)
  {
    
    for(const auto & stripe : m_stripes_pattern)
    {
        window.draw(*stripe);
    }
    
    window.draw(m_left_line);
    window.draw(m_top_line);
    window.draw(m_bottom_line);
    window.draw(m_right_line);
    
    window.draw(m_middle_line);
    
    window.draw(m_middle_circle);
    
    window.draw(m_left_top_corner_arc);
    window.draw(m_right_top_corner_arc);
    window.draw(m_left_bottom_corner_arc);
    window.draw(m_right_bottom_corner_arc);
    
    window.draw(m_left_goal_area);
    window.draw(m_right_goal_area);
    
    window.draw(m_left_penalty_area);
    window.draw(m_right_penalty_area);
    
    //USED FOR DEBUG
    //window.draw(m_left_penalty_mark);
    //window.draw(m_right_penalty_mark);
    
    //window.draw(m_field_middle_mark);
  }
  void shutdown()
  {
    
  }
  
  FieldSide goal_area_collision(const AABB & object)
  {
    auto left_pos  = m_left_goal_area.getPosition();
    auto left_size = m_left_goal_area.getSize();
    
    auto right_pos  = m_right_goal_area.getPosition();
    auto right_size = m_right_goal_area.getSize();
    
    if(object.intersects(AABB{left_pos.x,left_pos.y,left_size.x,left_size.y})) return FieldSide::LEFT;
    if(object.intersects(AABB{right_pos.x,right_pos.y,right_size.x,right_size.y})) return FieldSide::RIGHT;
    return FieldSide::UNKNOWN;
  }
  FieldSide penalty_area_collision(const AABB & object)
  {
    auto left_pos  = m_left_penalty_area.getPosition();
    auto left_size = m_left_penalty_area.getSize();
    
    auto right_pos  = m_right_penalty_area.getPosition();
    auto right_size = m_right_penalty_area.getSize();
    
    if(object.intersects(AABB{left_pos.x,left_pos.y,left_size.x,left_size.y})) return FieldSide::LEFT;
    if(object.intersects(AABB{right_pos.x,right_pos.y,right_size.x,right_size.y})) return FieldSide::RIGHT;
    return FieldSide::UNKNOWN;
  }
  
  sf::Vector2f get_penalty_mark(FieldSide side)
  {
    if(side == FieldSide::LEFT)
      return m_left_penalty_mark.getPosition();
      
    return m_right_penalty_mark.getPosition();
  }
  sf::Vector2f get_field_middle_mark()
  {
    return m_field_middle_mark.getPosition();
  }
  
private:
  const sf::Color LIGHT_COLOR = sf::Color(70,137,68);
  const sf::Color DARK_COLOR = sf::Color(63,122,57);
  
  const float m_mark_size = 18.f; //BALL TEXTURE SIZE
  
  std::vector<std::unique_ptr<sf::RectangleShape>> m_stripes_pattern;
  
  sf::RectangleShape m_left_line;
  sf::RectangleShape m_top_line;
  sf::RectangleShape m_bottom_line;
  sf::RectangleShape m_right_line;
  sf::RectangleShape m_middle_line;
  
  sf::CircleShape    m_middle_circle;
  
  sf::CircleShape    m_left_top_corner_arc;
  sf::CircleShape    m_right_top_corner_arc;
  sf::CircleShape    m_left_bottom_corner_arc;
  sf::CircleShape    m_right_bottom_corner_arc;
  
  sf::RectangleShape m_left_goal_area;
  sf::RectangleShape m_right_goal_area;
  
  sf::RectangleShape m_left_penalty_area;
  sf::RectangleShape m_right_penalty_area;
  
  sf::RectangleShape m_left_penalty_mark;
  sf::RectangleShape m_right_penalty_mark;
  
  sf::RectangleShape m_field_middle_mark;
};
