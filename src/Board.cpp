#include "Board.h"

Board::Board(){ clear(); }

void Board::clear(){
    for(auto &row : g_) row.fill(0);
    for(auto &row : original_) row.fill(0);
}

void Board::resetToOriginal(){ g_ = original_; }

int  Board::get(int r,int c) const { return g_[r][c]; }
bool Board::isEmpty(int r,int c) const { return g_[r][c] == 0; }

bool Board::validAt(int r,int c,int v) const {
    if (v < 1 || v > 9) return false;
    for(int i=0;i<9;++i){
        if(g_[r][i]==v) return false;
        if(g_[i][c]==v) return false;
    }
    int br=(r/3)*3, bc=(c/3)*3;
    for(int i=0;i<3;++i) for(int j=0;j<3;++j)
        if(g_[br+i][bc+j]==v) return false;
    return true;
}

bool Board::set(int r,int c,int v){
    if (v==0){ g_[r][c]=0; return true; }
    int prev = g_[r][c];
    g_[r][c]=0;
    bool ok = validAt(r,c,v);
    g_[r][c] = ok ? v : prev;
    return ok;
}

bool Board::loadPreset(const Grid& g){
    g_ = g;
    original_ = g;
    // Validate clues against each other
    for(int r=0;r<9;++r){
        for(int c=0;c<9;++c){
            int v = g_[r][c];
            if(v==0) continue;
            g_[r][c]=0;
            if(!validAt(r,c,v)) return false;
            g_[r][c]=v;
        }
    }
    return true;
}

Board::Grid Board::getGrid() const { return g_; }
void Board::setGrid(const Grid& g){ g_ = g; }

std::vector<Board::Grid> Board::puzzleBank(){
    std::vector<Grid> out;
    out.push_back({{
        {5,3,0,0,7,0,0,0,0},
        {6,0,0,1,9,5,0,0,0},
        {0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},
        {4,0,0,8,0,3,0,0,1},
        {7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},
        {0,0,0,4,1,9,0,0,5},
        {0,0,0,0,8,0,0,7,9}
    }});
    out.push_back({{
        {0,0,0,2,6,0,7,0,1},
        {6,8,0,0,7,0,0,9,0},
        {1,9,0,0,0,4,5,0,0},
        {8,2,0,1,0,0,0,4,0},
        {0,0,4,6,0,2,9,0,0},
        {0,5,0,0,0,3,0,2,8},
        {0,0,9,3,0,0,0,7,4},
        {0,4,0,0,5,0,0,3,6},
        {7,0,3,0,1,8,0,0,0}
    }});
    out.push_back({{
        {0,0,0,0,0,0,0,1,2},
        {0,0,0,0,0,7,0,0,0},
        {0,0,1,0,9,0,5,0,0},
        {0,0,0,5,0,0,0,0,0},
        {0,2,0,0,7,0,0,9,0},
        {0,0,0,0,0,3,0,0,0},
        {0,0,5,0,6,0,9,0,0},
        {0,0,0,1,0,0,0,0,0},
        {3,6,0,0,0,0,0,0,0}
    }});
    out.push_back({{
        {2,0,0,6,0,0,0,0,0},
        {0,0,0,0,0,3,0,8,5},
        {0,0,0,0,0,0,0,1,0},
        {0,0,5,0,0,0,0,0,0},
        {0,7,0,0,4,0,0,0,0},
        {0,0,0,0,0,0,3,0,0},
        {0,1,0,0,0,0,0,0,0},
        {0,0,0,7,0,0,0,0,0},
        {0,0,0,0,0,0,0,4,0}
    }});
    out.push_back({{
        {0,0,0,0,0,0,2,0,0},
        {0,8,0,0,7,0,0,9,0},
        {6,0,2,0,0,0,5,0,0},
        {0,7,0,0,6,0,0,0,0},
        {0,0,0,9,0,1,0,0,0},
        {0,0,0,0,2,0,0,1,0},
        {0,0,6,0,0,0,1,0,2},
        {0,5,0,0,3,0,0,6,0},
        {0,0,1,0,0,0,0,0,0}
    }});
    return out;
}
