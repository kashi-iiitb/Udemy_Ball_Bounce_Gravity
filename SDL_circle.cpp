#include <iostream>
#include <SDL2/SDL.h>
#include <memory>

const float PPM = 100.0f; // Pixels Per Meter (1 meter = 100 pixels)
const float GRAVITY = 9.81f; // Gravity in m/s^2
const int FLOOR_DIST = 4;
const float CEREST = 0.8;
const float dt = 0.02;

const	int posX=100;
const    int posY=100;
const    int sizeX=800;
const    int sizeY=600;

enum class direction{UP, DOWN};


class Ball{
public:
	void update(){
		switch(ball_dir){
			case direction::DOWN:
				cur_vel += GRAVITY*dt;
				cur_pos += cur_vel*dt;
				if(cur_pos>=FLOOR_DIST){
					ball_dir = direction::UP;
					cur_vel *= CEREST;
					cur_pos = FLOOR_DIST;
				}
				break;
			case direction::UP:
				cur_vel -= GRAVITY*dt;
				cur_pos -= cur_vel*dt;
				if(cur_vel<=0){
					ball_dir = direction::DOWN;
					cur_vel = 0;
				}
				break;
		}
		centerX = 100;
		centerY = 100+cur_pos*PPM; 
	}
	// Draw circle using midpoint circle algorithm
	void drawCircle(SDL_Renderer * renderer)
	{
		const int32_t diameter = (radius * 2);

		int32_t x = (radius - 1);
		int32_t y = 0;
		int32_t tx = 1;
		int32_t ty = 1;
		int32_t error = (tx - diameter);

		while (x >= y)
		{
			//  Each of the following renders an octant of the circle
			SDL_RenderDrawPoint(renderer, centerX + x, centerY - y);
			SDL_RenderDrawPoint(renderer, centerX + x, centerY + y);
			SDL_RenderDrawPoint(renderer, centerX - x, centerY - y);
			SDL_RenderDrawPoint(renderer, centerX - x, centerY + y);
			SDL_RenderDrawPoint(renderer, centerX + y, centerY - x);
			SDL_RenderDrawPoint(renderer, centerX + y, centerY + x);
			SDL_RenderDrawPoint(renderer, centerX - y, centerY - x);
			SDL_RenderDrawPoint(renderer, centerX - y, centerY + x);
			if (error <= 0)
			{
				++y;
				error += ty;
				ty += 2;
			}

			if (error > 0)
			{
				--x;
				tx += 2;
				error += (tx - diameter);
			}
		}
	}
	Ball(){
		centerX = 100;
		centerY = 100;
		radius = 20;
		cur_vel=0;
		cur_pos=0;
		ball_dir = direction::DOWN;
	}
private:
	int centerX, centerY;
	float radius;
	float cur_vel=0, cur_pos=0;
	direction ball_dir = direction::DOWN;
};

int main(){

    SDL_Window *window;
    SDL_Renderer *renderer;

    if(SDL_Init(SDL_INIT_VIDEO)!=0){
        std::cout << "Failed to initialize SDL\n";
        return -1;
    }

    window = SDL_CreateWindow("Server", posX, posY, sizeX, sizeY, SDL_WINDOW_SHOWN);

    if(window == nullptr){
        std::cout << "Failed to create window for SDL:" << SDL_GetError() <<"\n";
        return -1;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(renderer == nullptr){
        std::cout << "Failed to render the window for SDL:" << SDL_GetError() <<"\n";
        return -1;
    }

	bool running = true;		
	SDL_Event event;
	Ball ball;
	
	while (running){
        while (SDL_PollEvent(&event)){
            if (event.type == SDL_QUIT){
                running = false;
                break;
            }
        }

		ball.update();
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    	SDL_RenderClear(renderer); 
		SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
		ball.drawCircle(renderer);
		SDL_RenderDrawLineF(renderer, 0, 520, 799, 520);
		SDL_RenderPresent(renderer);
		SDL_Delay(20);
	}
    
}
