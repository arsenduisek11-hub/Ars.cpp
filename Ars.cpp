// ЭТО ЛИШЬ КУСОК КОДА
#include <SDL2/SDL.h>
#include <vector>
#include <string>
#include <ctime>

const int W = 800;
const int H = 600;
const int TITLE_H = 25;

struct Window {
    int x, y, w, h;
    std::string title;
    bool active;
};

std::vector<Window> wins;
SDL_Renderer* ren;

void openUrl(const char* url) {
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "termux-open-url '%s'", url);
    system(cmd);
}

void drawWin(const Window& win) {
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 200);
    SDL_Rect shadow = {win.x + 3, win.y + 3, win.w, win.h};
    SDL_RenderFillRect(ren, &shadow);
    
    SDL_SetRenderDrawColor(ren, 230, 230, 240, 255);
    SDL_Rect body = {win.x, win.y, win.w, win.h};
    SDL_RenderFillRect(ren, &body);
    
    SDL_SetRenderDrawColor(ren, 70, 130, 200, 255);
    SDL_Rect head = {win.x, win.y, win.w, TITLE_H};
    SDL_RenderFillRect(ren, &head);
    
    SDL_SetRenderDrawColor(ren, 100, 100, 120, 255);
    SDL_RenderDrawRect(ren, &body);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("ArsenOS", 
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        W, H, SDL_WINDOW_SHOWN);
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    
    wins.push_back({50, 50, 300, 200, "Калькулятор", true});
    wins.push_back({400, 100, 350, 250, "Редактор", false});
    
    bool run = true;
    SDL_Event ev;
    int drag = -1, dx = 0, dy = 0;
    
    while(run) {
        while(SDL_PollEvent(&ev)) {
            if(ev.type == SDL_QUIT) run = false;
            
            if(ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                drag = -1;
                for(int i = wins.size()-1; i >= 0; i--) {
                    auto& w = wins[i];
                    if(ev.button.x >= w.x && ev.button.x <= w.x+w.w &&
                       ev.button.y >= w.y && ev.button.y <= w.y+TITLE_H) {
                        drag = i;
                        dx = ev.button.x - w.x;
                        dy = ev.button.y - w.y;
                        for(auto& ww : wins) ww.active = false;
                        w.active = true;
                        break;
                    }
                }
            }
            
            if(ev.type == SDL_MOUSEBUTTONUP && ev.button.button == SDL_BUTTON_LEFT) {
                drag = -1;
            }
            
            if(ev.type == SDL_MOUSEMOTION && drag != -1) {
                wins[drag].x = ev.motion.x - dx;
                wins[drag].y = ev.motion.y - dy;
                if(wins[drag].x < 0) wins[drag].x = 0;
                if(wins[drag].y < 0) wins[drag].y = 0;
            }
        }
        
        // фон
        for(int y = 0; y < H; y++) {
            int c = 40 + y * 50 / H;
            SDL_SetRenderDrawColor(ren, c/2, c/3, c, 255);
            SDL_RenderDrawLine(ren, 0, y, W, y);
        }
        
        for(int i = 0; i < wins.size(); i++) if(!wins[i].active) drawWin(wins[i]);
        for(int i = 0; i < wins.size(); i++) if(wins[i].active) drawWin(wins[i]);
        
        
        SDL_SetRenderDrawColor(ren, 50, 50, 70, 255);
        SDL_Rect bar = {0, H-40, W, 40};
        SDL_RenderFillRect(ren, &bar);
        
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
    
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
