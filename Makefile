when compiling firstcopy  gcc -ggdb3 -O0 -std=c11 -Wall -Wextra -Wshadow  -o filter filter.c helpers.c -lm
then if u want gray scale ./filter -g nameofinputfile.bmp outfile.bmp
if u want sepia ./filter -s nameofinputfile.bmp outfile.bmp(whichever u want)
if u want blur ./filter -b nameofinputfile.bmp outfile.bmp
if u want reflection ./filter -r nameofinputfile.bmp outfile.bmp