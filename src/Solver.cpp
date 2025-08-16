#include "Solver.h"

bool Solver::findEmpty(const Board::Grid& g,int& r,int& c){
    for(int i=0;i<9;++i) for(int j=0;j<9;++j) if(g[i][j]==0){ r=i; c=j; return true; }
    return false;
}

bool Solver::valid(const Board::Grid& g,int r,int c,int v){
    for(int i=0;i<9;++i){
        if(g[r][i]==v) return false;
        if(g[i][c]==v) return false;
    }
    int br=(r/3)*3, bc=(c/3)*3;
    for(int i=0;i<3;++i) for(int j=0;j<3;++j) if(g[br+i][bc+j]==v) return false;
    return true;
}

bool Solver::backtrack(Board::Grid& g){
    int r,c;
    if(!findEmpty(g,r,c)) return true;
    for(int v=1; v<=9; ++v){
        if(valid(g,r,c,v)){
            g[r][c] = v;
            if(backtrack(g)) return true;
            g[r][c] = 0;
        }
    }
    return false;
}

std::optional<Board::Grid> Solver::solve(const Board::Grid& grid){
    Board::Grid g = grid;
    if(backtrack(g)) return g;
    return std::nullopt;
}
