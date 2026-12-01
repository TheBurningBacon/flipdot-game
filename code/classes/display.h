//display.h
#pragma once
#include <iostream>
#include <tuple>
#include <vector>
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

  void place_shape(int pos_x,int pos_y,vector<vector<tuple<int,int,int>>> shape) {
    for (size_t x=0;x<shape.size();x++) {
      for (size_t y=0;y<shape[x].size();y++) {
        set_pixel(pos_x+x,pos_y+y,shape[x][y]);
      }
    }
  }

  
  void place_shape(int pos_x,int pos_y,vector<vector<Color>> shape) {
    
    if (!shape.empty()) {
      for (size_t x=0;x<shape.size();x++) {
        for (size_t y=0;y<shape[0].size();y++) {
          set_pixel(pos_x+x,pos_y+y,shape[x][y]);
          
        }
      }
    }
  }

  void write_text(string text,Color color,int pos_x,int pos_y) {
    int count=0;
    for (char c: text) {
      vector<vector<Color>> letter = convert_array(get_letter(c),color);
      place_shape(pos_x,pos_y+(4*count),letter);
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
};

