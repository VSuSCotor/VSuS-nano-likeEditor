#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stringOprations.h"


/*
size_t filelen(FILE * fptr){

  if(fptr == NULL) return 0;

  int pos = ftell(fptr);
  fseek(fptr, 0l, SEEK_END);

  int ret = ftell(fptr);
  fseek(fptr, pos, SEEK_SET);
  return ret;
  
}
*/


typedef enum{
  none,
  line,
  page
} render_e;

typedef struct {
  char *get;
  size_t len; //including \0
  size_t cap;
}string;


int sappend(string *s, char c){
  
  if(s == NULL)
    return -1;

  if(s->len >= s->cap){
      s->cap *= 2;
      s->get = realloc(s->get, sizeof(*(s->get)) * s->cap);
  }

  //s[count] = '\0'
  s->get[s->len - 1] = c;
  s->get[s->len] = '\0';
  s->len++;
  return 0;
}

int sinsertchar(string *s, int i, char c){

  sappend(s, '\0');
  addchar(s->get, i, c);

  return 0;
}



typedef struct{
  string * table;
  size_t count;
  size_t cap;
} list_t;

void inclist(list_t *l){
  
  if(l->count >= l->cap){
    l->cap *= 2;
    l->table = realloc(l->table, sizeof(*(l->table)) * l->cap);
  }
  
  char *c = malloc(1 * sizeof(char));
  c[0] = '\0';
  l->table[l->count] = (string) {c, 1, 1};
  l->count++;

}



void savefile(list_t * data, const char * path){
  FILE *fptr;
  fptr = fopen(path, "w");
  for(size_t i = 0; i < data->count; i++){
    fprintf(fptr, "%s", data->table[i].get);
  }
  fclose(fptr);
}

void edit(const char * path){

#define TAB_TO_SPACES 3


  initscr();
  raw();
  keypad(stdscr, TRUE);
  noecho();

  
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
      fptr = fopen(path, "w+");
      fprintf(fptr, "\n");
    }
    
    else{
      endwin();
      return;
    }
  }



  //variables
  size_t cury = 0;
  size_t curx = 0;
  size_t curxtemp = 0;
  size_t pageoffset_y = 0;
  size_t pageoffset_x = 0;
  //  size_t file_Length;
  
  _Bool isended = FALSE;
  _Bool dosave = FALSE;

  render_e renderStatus = page;
  
  list_t data = (list_t){
    malloc(sizeof(string) * 1),
    1,
    1
  };
  data.table[0] = (string){malloc(1 * sizeof(char)), 1, 1};
  data.table[0].get[0] = '\0';

  
  //store the file
  size_t line_index = 0;
  while(1){
    int c = getc(fptr);
    
    if(c == EOF) break;

    if(c == '\t'){
      for(int i = 0; i < TAB_TO_SPACES; i++)
	      sappend(data.table + line_index, ' ');
    }
    else
      sappend(data.table + line_index, c);
    
    if(c == '\n'){
      line_index++;
      inclist(&data);
    }
  }
  fclose(fptr);



  while(!isended){


    dosave = FALSE;


    
    //page offset handle
    if(cury + 1 > pageoffset_y + getmaxy(stdscr)){
      pageoffset_y = cury + 1 - getmaxy(stdscr);
      renderStatus = page;
    }

    if(cury < pageoffset_y){
      pageoffset_y = cury;
      renderStatus = page;
    }

    if(curx + 1 > pageoffset_x + getmaxx(stdscr)){
      pageoffset_x = curx + 1 - getmaxx(stdscr);
      renderStatus = page;
    }
    
    if(curx < pageoffset_x){
      pageoffset_x = curx;
      renderStatus = page;
    }

    //renders
    if(renderStatus == page){
      curs_set(0);
      erase();
      move(0, 0);
      
      for(int i = 0; i < getmaxy(stdscr) && i + pageoffset_y < data.count; i++){
	
      	if(data.table[i + pageoffset_y].len - 1 <= pageoffset_x){
      	  printw("\n");
      	  continue;
      	}
  	
      	char s[data.table[i + pageoffset_y].len - pageoffset_x];
      	strcpy(s, data.table[i + pageoffset_y].get + pageoffset_x);
      	if(data.table[i + pageoffset_y].len - 1 > getmaxx(stdscr) + pageoffset_x){
      	  //s[getmaxx(stdscr)-1] = '#';
      	  s[getmaxx(stdscr)] = '\0';
      	}
      	printw("%s", s);
      }
        renderStatus = none;
    }

    else if(renderStatus == line){
      curs_set(0);
      
      move(cury - pageoffset_y, 0);
      clrtoeol();
      
      
      char s[data.table[cury].len - pageoffset_x];
  	  strcpy(s, data.table[cury].get + pageoffset_x);
  	  if(data.table[cury].len - 1 > getmaxx(stdscr) + pageoffset_x){
    	  //s[getmaxx(stdscr)-1] = '#';
    	  s[getmaxx(stdscr)] = '\0';
	    }
      printw("%s", s);
      renderStatus = none;
    }


    
    //input handle
    curs_set(1);
    move(cury - pageoffset_y, curx - pageoffset_x);
    refresh();

    int c = getch();
   
    
    switch(c){

    case ERR:
      renderStatus = page;      
      break;
      
    case KEY_DOWN:
      if(cury < data.count - 1){
	      cury++;

	if(data.table[cury].len >= curxtemp + 2)
	  curx = curxtemp;

	else
	  curx = (data.table[cury].len >= 2)?
	          data.table[cury].len - 2 : data.table[cury].len - 1;
      }
      break;
    
    case KEY_UP:
      if(cury > 0){
	      cury--;

     	if(data.table[cury].len >= curxtemp + 2)
	      curx = curxtemp;

	else
	  curx = (data.table[cury].len >= 2)?
	          data.table[cury].len - 2 : data.table[cury].len - 1;
      }
      break;

    case KEY_LEFT:
      if(curx > 0){
	    curx--;
	    curxtemp = curx;
      }

      else if(cury > 0){
	      cury--;

	      curx = (data.table[cury].len >= 2)?
	      data.table[cury].len - 2 : data.table[cury].len - 1;

      }
      break;
      
    case KEY_RIGHT:
      if(curx + 2 < data.table[cury].len){
	      curx++;
	      curxtemp = curx;
      }

      else if(cury + 1 < data.count){
	      cury++;
	      curx = 0;
      }
      break;


      
    case KEY_F(5):
      renderStatus = page;
      clear();
      break;

    case KEY_F(1):

      while(1){
	      clear();
	      mvprintw(0, 0, "EXITING!\ndo you want to save this new edit\?\?(y/n): \n   --this action CANNOT be undone!");
	      move(1, 41);
	      char ans =  getch();
      
      	if(ans == 'y'){
      	  dosave = TRUE;
      	  break;
      	}
      	else if(ans == 'n'){
      	  dosave = FALSE;
      	  break;
      	}
      }
      while(1){
	      clear();
      	mvprintw(0, 0, "are you sure you want to exit the editing menu?(y/n): \nany unsaved changes will be lost");
      	move(0, 53);
      	char ans = getch();
      	if(ans == 'y'){
      	  isended = TRUE;
          break;
	      }
	      else if(ans == 'n'){
	        isended = FALSE;
	        renderStatus = page;
	        break;
      	}
      }

      
      break;
      
    case KEY_F(2):

      mvprintw(getcury(stdscr), 0, "===>");
      
      mvprintw((cury + 1) - (pageoffset_y + (cury - pageoffset_y + 4 > (size_t) getmaxy(stdscr))? 5: 0), 0,
    	         "\n (%ld + %ldx, %ld + %ldy)(%ldch)\n---press anykey to remove     ",
	             pageoffset_x, curx, pageoffset_y, cury, strlen(data.table[cury].get)+1);
      
      getch();
      renderStatus = page;

      break;

    case '':
      savefile(&data, path);
      break;
      
    

    case '\n':{
    //Case'\r':
    //case KEY_ENTER:

      renderStatus = page;

      if(data.table[cury].get[data.table[cury].len - 2] != '\n'){
	      sappend(data.table + cury, '\n');
  	    inclist(&data);
      	curx = 0;
      	cury++;
      	break;
      }

      size_t captemp = data.table[cury].len;
      char *temp = malloc((long int)captemp * sizeof(char));
      strcpy(temp, data.table[cury].get + curx);

      // = strlen(temp); <this includes the \0 char az the length aswell>
      data.table[cury].len = curx + 1;
      //printw("%ld", data.table[cury].len);
      
      // cap stayed untouched and the unused memory is there for further use.
      data.table[cury].get[data.table[cury].len - 1] = '\0';
      sappend(&data.table[cury], '\n');
      
      inclist(&data);
      for(size_t i = data.count - 1; i > cury; i--){
        data.table[i] = (i > 0)? data.table[i-1] : (string){NULL, 0, 0};
      }

      data.table[cury + 1] = (string) {temp, strlen(temp) + 1, captemp};

      curx = 0;
      cury++;

      
      break;
    }

    case KEY_DC:
      
      //join lines
      if(curx >= data.table[cury].len - 2){
	      if(cury >= data.count - 1) break;
        
      	//remove \n in the former line
      	rmchar(data.table[cury].get, data.table[cury].len - 1);
      	data.table[cury].len--;
      
      	//add the targated line to the former line
      	for(size_t i = 0; i < data.table[cury + 1].len - 1; i++){
      	  sappend(&data.table[cury], data.table[cury + 1].get[i]);
      	}
      	
      	free(data.table[cury + 1].get);
      	     
      	//remove the targated line
      	for(size_t i = cury + 1; i <= data.count - 1; i++){
      	  data.table[i] = data.table[i + 1];
      	}
      	data.count--;
      	renderStatus = page;
      }

      //del a char
      else{
      	rmchar(data.table[cury].get, curx);
      	data.table[cury].len--;
      	renderStatus = line;
      }


      break;
      
    case KEY_BACKSPACE:

      //join lines
      if(curx <= 0){
      	if(cury <= 0) break;

      	//remove \n in the former line
      	rmchar(data.table[cury - 1].get, data.table[cury - 1].len - 1);
      	data.table[cury - 1].len--;
      
      	//add the targated line to the former line
      	size_t formerLineLen = data.table[cury - 1].len;
      	
      	for(size_t i = 0; i < data.table[cury].len - 1; i++){
      	  sappend(&data.table[cury - 1], data.table[cury].get[i]);
      	}
      
      	free(data.table[cury].get);
      
      	//remove the targated line
      	for(size_t i = cury; i < data.count - 1; i++){
      	  data.table[i] = data.table[i + 1];
      	}
      	data.count--;
      	cury--;
      	curx = formerLineLen - 1;
      	renderStatus = page;
      }
      
            //del a char
      else{
      	rmchar(data.table[cury].get, curx - 1);
      	data.table[cury].len--;
      	curx--;
      	renderStatus = line;
      }
      
      break;


    case '\t':{
      char temp[TAB_TO_SPACES];
      for(int i = 0; i < TAB_TO_SPACES; i++)
	    temp[i] = ' ';
      addrange(data.table[cury].get, 0, temp);
      data.table[cury].len += TAB_TO_SPACES;
      curx += TAB_TO_SPACES;
      renderStatus = line;
      
      break;
    }

    default:
      
      if( c < ' ' || c > '~')
	      break;
      
      sinsertchar(data.table + cury, curx, c);
      renderStatus = line;
      curx++;
      break;

    }
    
  }

  //ending menue!!!

  if(dosave){
    savefile(&data, path);
  }
  free(data.table);
  endwin();

}
