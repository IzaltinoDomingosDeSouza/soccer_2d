export module RectangleCollision;

export class AABB
{
public:
  float x;
  float y;
  float width;
  float height;
  
  AABB() {}
  AABB(float x,float y,float width,float height) : x{x}, y{y}, width{width}, height{height} {}
  
  bool intersects(const AABB & a) const
  {
    return intersects(AABB{x,y,width,height},a);
  }

  static bool intersects(const AABB & a, const AABB & b)
  {
    return (a.x < b.x + b.width  && a.x + a.width  > b.x) &&
           (a.y < b.y + b.height && a.y + a.height > b.y);
  }
};
