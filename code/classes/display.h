//display.h
#pragma once
#include <iostream>
#include <cstdlib>
#include <tuple>
#include <vector>
#include <algorithm>
#include "../text.h"

using namespace std;

vector<vector<Color>> convert_array(vector<vector<int>> letter,Color color) {
    vector<vector<Color>> new_letter;
    for (int x=0;x<(int)letter.size();x++) {
        vector<Color> row;
        for (int y=0; y<(int)letter[x].size();y++) {
            if (letter[x][y]==0) {
                row.push_back(tuple<int,int,int,int>(0,0,0,0));
            }
            else {
              row.push_back(color);
            }
        }
        new_letter.push_back(row);
    }
    return new_letter;
}

//Class that saves the grid state and is updated rather than the screen
//This way we can seperate the game and the actual screen 
class Display {
private:
  int size_x;
  int size_y;
  vector<vector<tuple<int,int,int,int>>> grid;//list of collumns(also a list) of (r,g,b,a)
public:
  Display(int size_x,int size_y) : size_x(size_x), size_y(size_y) {


    //initializes the grid to all false
    //false == dark side
    //true == brid side
    for (int x=0;x<size_x;x++) {
      vector<tuple<int,int,int,int>> collumn;
      for (int y=0;y<size_y;y++) {
        collumn.push_back((tuple<int,int,int,int>){0,0,0,255});
      }
      grid.push_back(collumn);
    }
  }

  void set_pixel(int x,int y,tuple<int,int,int> color) {
    auto [r,g,b] = color;
    set_pixel(x,y,Color{r,g,b,255});
  }

  void set_pixel(int x,int y,Color color) {
    if (x < 0 || x >= size_x || y < 0 || y >= size_y) {
      return;
    }
    
    auto [s_r,s_g,s_b,s_a] = grid[x][y];
    auto [n_r,n_g,n_b,n_a] = color;

    if (s_a+n_a>255) {
      s_a-=s_a+n_a-255;}

    int f_a=n_a+s_a;
    int f_r=((s_r*s_a)+(n_r*n_a))/255;
    int f_g=((s_g*s_a)+(n_g*n_a))/255;
    int f_b=((s_b*s_a)+(n_b*n_a))/255;
    
    grid[x][y]={f_r,f_g,f_b,f_a};
  }

  tuple<int,int,int> get_pixel(int x,int y) {
    return {get<0>(grid[x][y]),get<1>(grid[x][y]),get<2>(grid[x][y])};
  }

  tuple<int,int,int,int> get_pixel(int x,int y,bool alpha) {
    return grid[x][y];
  }

  int get_size_x() {
    return size_x;
  }

  int get_size_y() {
    return size_y;
  }

  void fill(tuple<int,int,int> color) {
    auto [r,g,b] = color;
    fill(Color{r,g,b,255});
  }

  void fill(Color color) {
    for (int x=0;x<size_x;x++) {
      for (int y=0;y<size_y;y++) {
        set_pixel(x,y,color);
      }
    }
  }

  void draw_rectangle(int pos_x, int pos_y, int rectangle_size_x, int rectangle_size_y, Color color, bool filled=true) {
    if (rectangle_size_x <= 0 || rectangle_size_y <= 0) {
      return;
    }

    long long right = static_cast<long long>(pos_x) + rectangle_size_x;
    long long bottom = static_cast<long long>(pos_y) + rectangle_size_y;
    int start_x = static_cast<int>(max(0LL, static_cast<long long>(pos_x)));
    int end_x = static_cast<int>(min(static_cast<long long>(size_x), right));
    int start_y = static_cast<int>(max(0LL, static_cast<long long>(pos_y)));
    int end_y = static_cast<int>(min(static_cast<long long>(size_y), bottom));

    for (int x=start_x; x<end_x; x++) {
      for (int y=start_y; y<end_y; y++) {
        if (filled || x == pos_x || x == right - 1 || y == pos_y || y == bottom - 1) {
          set_pixel(x, y, color);
        }
      }
    }
  }

  void draw_rectangle(int pos_x, int pos_y, int rectangle_size_x, int rectangle_size_y, tuple<int,int,int> color, bool filled=true) {
    auto [r,g,b] = color;
    draw_rectangle(pos_x, pos_y, rectangle_size_x, rectangle_size_y, Color{r,g,b,255}, filled);
  }

  void draw_circle(int pos_x, int pos_y, int radius, Color color, bool filled=true) {
    if (radius < 0) {
      return;
    }

    long long left = static_cast<long long>(pos_x) - radius;
    long long right = static_cast<long long>(pos_x) + radius;
    long long top = static_cast<long long>(pos_y) - radius;
    long long bottom = static_cast<long long>(pos_y) + radius;
    int start_x = static_cast<int>(max(0LL, left));
    int end_x = static_cast<int>(min(static_cast<long long>(size_x) - 1, right));
    int start_y = static_cast<int>(max(0LL, top));
    int end_y = static_cast<int>(min(static_cast<long long>(size_y) - 1, bottom));
    long double outer_radius_squared = static_cast<long double>(radius) * radius;
    long double inner_radius = max(0, radius - 1);
    long double inner_radius_squared = inner_radius * inner_radius;

    for (int x=start_x; x<=end_x; x++) {
      for (int y=start_y; y<=end_y; y++) {
        long double dx = static_cast<long double>(x) - pos_x;
        long double dy = static_cast<long double>(y) - pos_y;
        long double distance_squared = dx * dx + dy * dy;
        if (distance_squared <= outer_radius_squared &&
            (filled || radius == 0 || distance_squared > inner_radius_squared)) {
          set_pixel(x, y, color);
        }
      }
    }
  }

  void draw_circle(int pos_x, int pos_y, int radius, tuple<int,int,int> color, bool filled=true) {
    auto [r,g,b] = color;
    draw_circle(pos_x, pos_y, radius, Color{r,g,b,255}, filled);
  }

  void draw_line(tuple<int,int> start, tuple<int,int> end, Color color, int width=1) {
    if (width <= 0) {
      return;
    }

    auto [start_x,start_y] = start;
    auto [end_x,end_y] = end;
    long long x = start_x;
    long long y = start_y;
    long long target_x = end_x;
    long long target_y = end_y;
    long long dx = llabs(target_x - x);
    long long dy = llabs(target_y - y);
    long long step_x = x < target_x ? 1 : -1;
    long long step_y = y < target_y ? 1 : -1;
    long long error = dx - dy;
    int brush_start = -width / 2;
    int brush_end = brush_start + width;

    while (true) {
      for (int offset_x=brush_start; offset_x<brush_end; offset_x++) {
        for (int offset_y=brush_start; offset_y<brush_end; offset_y++) {
          long long pixel_x = x + offset_x;
          long long pixel_y = y + offset_y;
          if (pixel_x >= 0 && pixel_x < size_x && pixel_y >= 0 && pixel_y < size_y) {
            set_pixel(static_cast<int>(pixel_x), static_cast<int>(pixel_y), color);
          }
        }
      }

      if (x == target_x && y == target_y) {
        break;
      }
      long long doubled_error = 2 * error;
      if (doubled_error > -dy) {
        error -= dy;
        x += step_x;
      }
      if (doubled_error < dx) {
        error += dx;
        y += step_y;
      }
    }
  }

  void draw_line(tuple<int,int> start, tuple<int,int> end, tuple<int,int,int> color, int width=1) {
    auto [r,g,b] = color;
    draw_line(start, end, Color{r,g,b,255}, width);
  }

  void place_shape(int pos_x,int pos_y,vector<vector<tuple<int,int,int>>> shape) {
    for (int x=0;x<(int)shape.size();x++) {
      for (int y=0;y<(int)shape[x].size();y++) {
        set_pixel(pos_x+x,pos_y+y,shape[x][y]);
      }
    }
  }

  void place_shape(int pos_x,int pos_y,Display surface) {
    vector<vector<Color>> shape = surface.get_grid();
    for (int x=0;x<(int)shape.size();x++) {
      for (int y=0;y<(int)shape[x].size();y++) {
        set_pixel(pos_x+x,pos_y+y,shape[x][y]);
      }
    }
  }

  
  void place_shape(int pos_x,int pos_y,vector<vector<Color>> shape) {
    
    if (!shape.empty()) {
      for (int x=0;x<(int)shape.size();x++) {
        for (int y=0;y<(int)shape[x].size();y++) {
          set_pixel(pos_x+x,pos_y+y,shape[x][y]);
          
        }
      }
    }
  }

  void write_text(string text,Color color,int pos_x,int pos_y) {
    int count=0;
    for (char c: text) {
      if (c >= 'a' && c <= 'z') {
        c = c - 'a' + 'A';
      }

      vector<vector<Color>> letter = convert_array(get_letter(c),color);
      if (c == ' ') {
        count++;
        continue;
      }

      place_shape(pos_x+(4*count),pos_y,letter);
      count++;
    }
  }

  void write_text(string text,tuple<int,int,int> color,int pos_x,int pos_y) {
    auto [r,g,b] = color;
    write_text(text,Color{r,g,b,255},pos_x,pos_y);
  }

  void print() {
    //swap the x and y for printing becuase it's printing in rows not collumns
    for (int y=0;y<size_y;y++) {
      for (int x=0;x<size_x;x++) {
        auto [r,g,b,a] = grid[x][y];
        
        cout << "\033[48;2;" << r << ";" << g << ";" << b << "m" << " " << "\033[0m";
        
      }
      //end of x-loop
      cout << endl;
    }
    //end of y-loop
  }

  vector<vector<Color>> get_grid() {
    return grid;
  }
};

