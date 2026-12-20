#include <ncurses.h>
#include <stdio.h>

typedef enum{
  none,
  line,
  page
} render_e;
  

void edit(const char * path){

  initscr();
  raw();
  keypad(stdscr, TRUE);

  FILE *fptr;
  fptr = fopen(path, "r+");

  if(fptr == NULL){
    printw("no such file, would you want to create one? (y/n): ");
    int x, y;
    x = getcurx(stdscr);
    y = getcury(stdscr);
    printw("\nprogam will exit on 'n'.");

    move(y, x);
    char c = getch();
    if(c == 'y'){
      fptr = fopen(path, "w");
    }
    
    else{
      endwin();
      return;
    }
  }

  //variables
  size_t cury = 0;
  size_t curx = 0;
  size_t pageoffset_y = 0;
  size_t pageoffset_x = 0;
  _Bool isended = false;
  render_e renderStatus = page;
  
  while(!isended){

    timeout(100);
    
    if(cury > pageoffset_y + getmaxy(stdscr)){
      pageoffset_y = cury - getmaxy(stdscr);
      renderStatus = page;
    }

    if(cury < pageoffset_y){
      pageoffset_y = cury;
      renderStatus = page;
    }

    if(curx > pageoffset_x + getmaxx(stdscr)){
      pageoffset_x = curx - getmaxx(stdscr);
      renderStatus = page;
    }
    
    if(curx < pageoffset_x){
      pageoffset_x = curx;
      renderStatus = page;
    }

    if(renderStatus == page){
      clear();
      char s[getmaxx(stdscr) + 1];
      // while(fgets(s, getmaxx(stdscr) + 1, fptr) != NULL){
      for(int i = 0; i < getmaxy(stdscr); i++){
   if(fgets(s, getmaxx(stdscr) + 1, fptr) == NULL)
     break;
   printw("%s", s);
      }
      renderStatus = none;
      move(cury, cury);
    }

     char s[getmaxx(stdscr) + 1];
      if(fgets(s, getmaxx(stdscr) + 1, fptr) != NULL)
   printw("%s", s);

      refresh();
    }

    
    refresh();
    

    
  }
  

  endwin();

}




int main(){
  
  char path[256] = "/home/vsuscotor/Desktop/VSuSTextEditor/beta/v2/editor.c";
  
  //scanf("%s256", path);
  edit(path);
  
  return 0;
}
