#include <SFML/Graphics.hpp>
#include <iostream>
#include <stdio.h>

#include "physics.h"

sf::WindowBase* base;

sf::Vector2f get_mouse_pos_center(sf::Sprite s)
{
  sf::Vector2f scale = s.getGlobalBounds().size/2.0f;

  sf::Vector2f pos = (sf::Vector2f)sf::Mouse::getPosition(*base);

  pos.x -= scale.x;
  pos.y -= scale.y;
  return pos;
}

int main()
{
    // Create the main window
    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "SFML window");

    base = &window;
    
    window.setFramerateLimit(60);

    // Load a sprite to display
    const sf::Texture texture("planet.png");
    //sf::Sprite sprite(texture);

    // Create a graphical text to display
    const sf::Font font("arial.ttf");
    sf::Text text(font, "Hello SFML", 50);

    PO* a = new PO(sf::Vector2f(0,0), sf::Vector2f(0,0), texture, 10.0f);
    a->position = sf::Vector2f(250,250);
    a->velocity = sf::Vector2f(0, 0.001f);

    PO* b = new PO(sf::Vector2f(0,0), sf::Vector2f(0,0), texture, 10000000.0f);
    b->position = sf::Vector2f(510,250);

    a->update_position();
    b->update_position();

    Physics p = Physics();
    p.objs.push_back(a);
    p.objs.push_back(b);
    
    p.timescale = 1000;

    Physics p_line = Physics();

    bool isHeld = false;

    sf::Vector2f start_drag;
    sf::Vector2f end_drag;
    bool spawn_reset = false;

    float new_mass = 1;
    float scale = 1;

    int orbit_line_resolution = 100;
    sf::VertexArray orbit_line(sf::PrimitiveType::LineStrip, orbit_line_resolution);

    sf::Vector2f last_mouse_pos;

    //orbit_line[0].position = sf::Vector2f(218.031f, 462.975f);
    //orbit_line[1].position = sf::Vector2f(20,10);
    
    // Start the game loop
    while (window.isOpen())
    {
        // Process events
        while (const std::optional event = window.pollEvent())
        {
            // Close window: exit
	  if (event->is<sf::Event::Closed>() || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
                window.close();

	  if (const auto* mouseWheelScrolled = event->getIf<sf::Event::MouseWheelScrolled>())
	    {
	      if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
		scale = 100000;
	      else
		scale = 1;
	      new_mass += mouseWheelScrolled->delta*scale;
	    }
        }

	    //sf::Vector2f mp = get_mouse_pos_center(sprite);
	
	//sprite.setPosition(mp);
        window.clear();
	if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	  {
	    if(!isHeld)
	      {
		isHeld = true;
		start_drag = (sf::Vector2f)sf::Mouse::getPosition(*base);
		//orbit_line[0].position = start_drag;
	      }
	    else
	      {
		if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
		  {
		    isHeld = false;
		    spawn_reset = true;
		  }
		if(!spawn_reset)
		  {
		    end_drag = (sf::Vector2f)sf::Mouse::getPosition(*base);
		    if((sf::Vector2f)sf::Mouse::getPosition(*base) != last_mouse_pos)
		      //p.objs.push_back(new PO(start_drag, (end_drag-start_drag)/10000.0f, texture, new_mass));
		      //if((end_drag-start_drag).x > 0 && (end_drag-start_drag).y > 0)
		      {
			p_line.copy(p);
			p_line.objs.push_back(new PO(start_drag, (end_drag-start_drag)/10000.0f, texture, new_mass));
			p_line.physics_sim_line(&orbit_line, p_line.objs.size()-1);
		      }
		  }
	      }
	  }
	else
	  {
	    if(isHeld)
	      {
		if(!spawn_reset)
		  {
		    end_drag = (sf::Vector2f)sf::Mouse::getPosition(*base);
		    p.objs.push_back(new PO(start_drag, (end_drag-start_drag)/10000.0f, texture, new_mass));
		  }
		//p_line.copy(p);
		//printf("%f %f %f %f (%f %f)\n", start_drag.x, start_drag.y, end_drag.x, end_drag.y, (end_drag-start_drag).x, (end_drag-start_drag).y);
		//p_line.physics_sim_line(&orbit_line, p_line.objs.size()-1);
		//printf("%f %f %f %f (%f %f)\n", start_drag.x, start_drag.y, end_drag.x, end_drag.y, (end_drag-start_drag).x, (end_drag-start_drag).y);
		//std::cout << end_drag-start_drag << '\n';
		
		isHeld = false;
		spawn_reset = false;

		for(int i=0; i < orbit_line_resolution; i++)
		  {
		    orbit_line[i].position = sf::Vector2f(0,0);
		  }
	      }
	  }
	last_mouse_pos = (sf::Vector2f)sf::Mouse::getPosition(*base);

	p.physics_sim();

	for(int i=0; i < p.objs.size(); i++)
	  {
	    window.draw(p.objs[i]->sprite);
	  }

	text.setString(std::to_string(new_mass));

	if(!spawn_reset)
	  window.draw(orbit_line);
	//text.setString(std::to_string(a->position.x) + ' ' + std::to_string(a->sprite.getPosition().y) + '\n' + std::to_string(b->sprite.getPosition().x) + ' ' + std::to_string(b->sprite.getPosition().y));
	//text.setString(std::to_string(a->position.x) + ' ' + std::to_string(a->sprite.getPosition().y) + ' ' + std::to_string(a->mass) + '\n');
	//text.setString(std::to_string(b->position.x) + ' ' + std::to_string(b->sprite.getPosition().y) + ' ' + std::to_string(b->mass) + '\n');

        // Draw the string
        window.draw(text);

        // Update the window
        window.display();
    }
}
