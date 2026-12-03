//scene.cpp
#pragma once
#include <iostream>
#include "display.h"
#include "../text.h"

using namespace std;

//parrent class scene, each scene will be a different game.
class Scene {
private:
    int frame_count=-1;//used for animations
    vector<tuple<int,int,int,vector<vector<Color>>,int,int>> animations;
    //start_frame,end_frame,loop_interval,shape,x,y
public:
    Scene() {}
    int tick(Display& screen) {
        frame_count++;

        for (auto a:animations) {
            if ((frame_count-get<0>(a))%get<2>(a)==0) {
                screen.place_shape(get<4>(a),get<5>(a),get<3>(a));
            }
        }
        size_t i = 0;
        while (i < animations.size()) {
            if (get<1>(animations[i])!=-1 && get<1>(animations[i])<frame_count) {
                animations[i] = std::move(animations.back());
                animations.pop_back();
            } else {
                ++i;
                
            }
        }

        
        return frame_count;
    }
    void add_animation(int start_frame,int end_frame,int loop_interval,vector<vector<Color>> shape,int x,int y) {
        animations.push_back({start_frame,end_frame,loop_interval,shape,x,y});
    }
    virtual void enter_scene(Display& screen) {
        cout << "test";
    }
    virtual void update(Display& screen,unordered_map<string,int> actions,string& scene) {
        
        if (actions["a"]) {
            screen.write_text("Test",{0,0,0},0,0);
        }
    }
    
};

//Main menu scene, just makes the pixel 1,1 on when "b" is pressed
class MainMenu : public Scene {
public:
    void enter_scene(Display& screen) override {
        screen.fill({0,0,0,255});
        screen.write_text("A",{255,255,255,255},7,4);
        screen.draw_circle(10,10,5,{255,0,0,255});
        //add_animation(0,-1,10,convert_array({{1,1,1,1,1,1},{1,1,1,1,1,1},{1,1,1,1,1,1},{1,1,1,1,1,1},{1,1,1,1,1,1}},{0,0,0,255}),6,3);
    }
    void update(Display& screen,unordered_map<string,int> actions,string& scene) override {
        int frame=tick(screen);

        
    }
};

class Platformer : public Scene {
    private:

    int playerX =0;
    int playerY =0;

    int levelsize_x =100;
    int levelsize_y =100;

    vector<vector<string>> level;

    public:
        void enter_scene(Display& screen) override {
            screen.fill(tuple<int,int,int>(0,0,0));
            for (int x=0;x<levelsize_x;x++) {
                vector<string> row;
                for (int y=0;y<levelsize_y;y++) {
                    row.push_back("");
                }
                level.push_back(row);
            }   
        }

         void update(Display& screen,unordered_map<string,int> actions,string& scene) override {
            
            //rendering
            //order: last-ontop
            screen.fill(tuple<int,int,int>(0,0,0));


         }

};