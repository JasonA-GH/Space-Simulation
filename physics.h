#include <vector>
#include <cmath>

const double G = 0.0000000000667430;

typedef class Physics_Object
{
public:
  sf::Vector2f position;
  sf::Vector2f velocity;
  sf::Texture texture;
  sf::Sprite sprite;
  float mass;

  Physics_Object(const sf::Texture& t)
    :sprite(t)
  {
    position = sf::Vector2f(0,0);
    velocity = sf::Vector2f(0,0);
    texture = t;
    //sprite.setTexture(*t);
    mass = 1;
  }

  Physics_Object(sf::Vector2f p, sf::Vector2f v, const sf::Texture& t, float _m)
    : sprite(t)
  {
    position = p;
    velocity = v;
    texture = t;
    //sprite.setTexture(*t);
    float s = _m/1000;
    if(s < 0.5f)
      s = 0.5f;
    else if(s >= 5.0f)
      s = 5.0f;
    sprite.setScale(sf::Vector2f(s, s));
    mass = _m;
  }

  Physics_Object(const sf::Texture& t, float _m)
    : sprite(t)
  {
    std::cout << "BROKEN\n";
    Physics_Object(sf::Vector2f(0,0), sf::Vector2f(0,0), t, _m);
  }
  
  void update_position()
  {
    position += velocity;
    sf::Vector2f sprite_offset = sf::Vector2f(sprite.getGlobalBounds().size.x/2, sprite.getGlobalBounds().size.y/2);
    sprite.setPosition(position-sprite_offset);
  }
} PO;

class Physics
{
public:
  Physics()
  {
    
  }
  std::vector<PO*> objs = std::vector<PO*>();

  float timescale = 1;

  void physics_sim()
  {
    for(int z=0; z < timescale; z++)
      {
	for(int i=0; i < objs.size(); i++)
	  {
	    //std::cout << "objs["<<i<<"]: " << objs[i]->velocity.x << ' ' << objs[i]->velocity.y << ' ' << objs[i]->mass << '\n';
	    for(int j=i+1; j < objs.size(); j++)
	      {
		sf::Vector2f p = pull(objs[i], objs[j]);
		//std::cout << dir(objs[i].position, objs[j].position).x << '\n';
		//std::cout << dist(objs[i].position, objs[j].position) << '\n';
		//std::cout << "objs["<<i<<"]: " << objs[i].velocity.x << ' ' << objs[i].velocity.y << '\n';
		objs[i]->velocity -= (p.x*dir(objs[i]->position, objs[j]->position));
		objs[j]->velocity -= (p.y*dir(objs[j]->position, objs[i]->position));
		//objs[j].update_position();
	      }

	    objs[i]->update_position();
	  }
      }
  }

  void physics_sim_line(sf::VertexArray* va, int obj)
  {
    int count = va->getVertexCount();
    //int dif = timescale/count;
    //int index = 0;
    //std::cout << objs.size() << ' ' << obj << '\n';
    for(int z=0; z < count; z++)
      {
	for(int x=0; x < timescale; x++)
	  {
	    for(int i=0; i < objs.size(); i++)
	      {
		//std::cout << "objs["<<i<<"]: " << objs[i]->velocity.x << ' ' << objs[i]->velocity.y << '\n';
		for(int j=i+1; j < objs.size(); j++)
		  {
		    //printf("%d %d %d %d\n", z, x, i, j);
		    sf::Vector2f p = pull(objs[i], objs[j]);
		    //std::cout << dir(objs[i].position, objs[j].position).x << '\n';
		    //std::cout << dist(objs[i].position, objs[j].position) << '\n';
		    //std::cout << "objs["<<i<<"]: " << objs[i].velocity.x << ' ' << objs[i].velocity.y << '\n';
		    objs[i]->velocity -= (p.x*dir(objs[i]->position, objs[j]->position));
		    objs[j]->velocity -= (p.y*dir(objs[j]->position, objs[i]->position));
		    //objs[j].update_position();
		  }

		objs[i]->update_position();
	      }
	    //	    if(z % count == 0)
	      {
		(*va)[z].position = objs[obj]->position;
		//index++;
	      }
	    //std::cout << objs[obj]->position.x << ' ' << objs[obj]->position.y << '\n';
	  }
      }
  }

  sf::Vector2f pull(PO* a, PO* b)
  {
    float d = dist(a->position, b->position);
    float rs = std::pow(d, 2);

    float x = (G*b->mass)/rs;
    float y = (G*a->mass)/rs;

    return sf::Vector2f(x, y);
    
    //G*m1*m2/r^2
  }


  float dist(sf::Vector2f a,  sf::Vector2f b)
  {
    float dx = std::abs(a.x-b.x);
    float dy = std::abs(a.y-b.y);
    return std::sqrt(dx*dx + dy*dy);
  }

  sf::Vector2f dir(sf::Vector2f a, sf::Vector2f b)
  {
    return sf::Vector2f(a.x-b.x, a.y-b.y).normalized();
  }

  void copy(Physics p)
  {
    objs = std::vector<PO*>();
    
    timescale = p.timescale;

    for(int i=0; i < p.objs.size(); i++)
      {
	objs.push_back(new PO(p.objs[i]->position, p.objs[i]->velocity, p.objs[i]->texture, p.objs[i]->mass));
      }
  }
};
