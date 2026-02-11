#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

int string_length(char *str) {
    int count = 0;
    if(!str) {
        return count;
    }

    while(str[count] != '\0') {
        count += 1;
    }
    return count;
}

answer_t ask_question(char *question, check_func *check, convert_func *convert) {
    int buf_siz = 100;
    char buf[buf_siz];

    do{
        print(question);
        read_string(buf, buf_siz);
    }while(!check(buf));
    return convert(buf);
}

bool is_number(char *str) {
    int lenght = strlen(str) - 1;  // 45 -> - tecken, 
    bool neg = str[0] == 45; 
    if(neg || isdigit(str[0]))
    {
        for(int l = 1; l <= lenght; ++l)
      {
          if(!isdigit(str[l])){
              return false;
          }
      }
    
    }
    return true;        
}

bool is_size(char *str) {
    return is_number(str) && str[0] != '-';   
}

int ask_question_int(char *question)
{
  answer_t answer = ask_question(question, is_number, (convert_func *) atoi);
  return answer.int_value; 
}

int ask_question_size(char *question)
{
  answer_t answer = ask_question(question, is_size, (convert_func *) atoi);
  return answer.int_value; 
}


bool not_empty(char *str)
{
  return strlen(str) > 0;
}

int clear_input_buffer(void)
{
    int c;
    do
    {
      c = getchar();
    }
    while (c != '\n' && c != EOF);

    return 0;
}

// lägger en sträng i *buf och retunerar längden
int read_string(char *buf, int buf_siz)
{
    int count = 0;
    int c;
    while(count < buf_siz - 1)
    {
        c = getchar();
        if(count > buf_siz - 1)
        {
            buf[count] = '\0';
            clear_input_buffer();
            return count + 1;
        }
        else if(c == '\n')
        {
            buf[count] = '\0';
            return count + 1;
        }
        else if(c == '\r')
        {
            getchar();
            buf[count] = '\0';
            return count + 2;
        }
        else
        {
            buf[count] = c;
            count += 1;
        }
        
    }
    return count; // ha med ?
}



char *ask_question_string(char *question)
{
  return ask_question(question, not_empty, (convert_func *) strdup).string_value;
}

static char get_char(char *val){
    return *val;
}

char ask_question_char(char *question)
{
  answer_t answer = ask_question(question, not_empty, (convert_func *) get_char);
  return answer.int_value;
}

void print(char *str) {
    while(*str != '\0') {
        putchar(*str);
        str++;
    }
    return;
}

void println(char *str) {
    print(str);
    print("\n");
    return;
}