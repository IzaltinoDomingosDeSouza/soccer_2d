export module GameApplication;

export class GameApplication
{
public:
  GameApplication() = default;
  ~GameApplication() = default;
  
  virtual void run() = 0;
  
private:
  virtual void init() = 0;
  virtual void update(float deltaTime) = 0;
  virtual void draw() = 0;
  virtual void shutdown() = 0;
};
