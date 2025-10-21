#include <iostream>
#include <cmath>
#include <SDL2/SDL.h>
#include "./draw/sdlwrapper.h"

const int step = 1;

void drawArc(int cx, int cy, int radius, int start, int end) {

    const double PI = 3.14159265358979323846;
    
    if (end < start)
        end += 360;
    
    for (int angle = start; angle < end; angle += step) {
        double rad1 = (angle - 90) * PI / 180;
        double rad2 = (angle + step - 90) * PI / 180;
        
        int x1 = cx + (int)(radius * cos(rad1));
        int y1 = cy + (int)(radius * sin(rad1));
        int x2 = cx + (int)(radius * cos(rad2));
        int y2 = cy + (int)(radius * sin(rad2));
        
        sdlw::drawLine(x1, y1, x2, y2);
    }
}


void draw_outline() {

    //ears
    drawArc(555, 235, 200, 300, 315);
    drawArc(695, 235, 200, 302, 315);
    drawArc(295, 235, 200, 45, 58);
    drawArc(425, 110, 20, 310, 50);
    drawArc(566, 110, 20, 310, 40);

    //smol legs
    drawArc(210, 460, 15, 75, 290);
    drawArc(310, 460, 15, 75, 285);
    drawArc(450, 460, 15, 75, 285);
    drawArc(550, 460, 15, 70, 285);
    
    //lines   
    //between legs
    sdlw::drawLine(225, 458, 295, 458);
    sdlw::drawLine(325, 458, 435, 458);
    sdlw::drawLine(465, 458, 535, 458);
    //between ears
    sdlw::drawLine(465, 130, 525, 130);
    
    //body
    drawArc(300, 300, 180, 283, 0);
    drawArc(325, 305, 200, 220, 270);
    drawArc(490, 325, 150, 100, 150);
    drawArc(300, 420, 300, 0, 17);
    drawArc(240, 305, 400, 58, 98);

    //tail
    drawArc(170, 165, 150, 198, 245);
    drawArc(198, 132, 150, 210, 240);
    drawArc(50, 215, 20, 235, 60);
}

void draw_face() {

    //whiskers
    drawArc(260, 560, 400, 10, 18);
    drawArc(395, 600, 400, 350, 358);

    drawArc(690, 570, 400, 350, 358);
    drawArc(625, 600, 400, 0, 8);

    //eyes
    sdlw::drawFillCircle(555, 190, 12);
    sdlw::drawFillCircle(435, 190, 12);

    //mlem
    drawArc(480, 190, 15, 90, 220);
    drawArc(510, 190, 15, 150, 270);
}

void render() {
    sdlw::setColor(255, 0, 255);  //violet

    draw_outline();
    draw_face();

    sdlw::updateGraphics();
}

int main() {

    bool quit = false;
    SDL_Event e;
    
    std::cout << "Window is open. Press ESC to close." << std::endl;
    
    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT ||  //CTRL + C
               (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)) { //ESC
                quit = true;
            }
        }
        
        //called here so it renders even when moving the window
        render();
        
        SDL_Delay(16);
    }
    
    return 0;
}