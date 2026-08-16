#ifndef PARSER_H
#define PARSER_H
int parse_array(int fd, char ***args, int *argc);
void free_args(char **args, int argc);
#endif