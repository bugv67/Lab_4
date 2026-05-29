// part 0b
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//    Global Variables
char debug_mode = 0;          // 0  off, 1  on
char file_name[128] = "";     // empty string init
int unit_size = 1;            // default size is 1
unsigned char mem_buf[10000]; // memory buffer
size_t mem_count = 0;         // counts how many bytes are loaded

struct fun_desc
{ // for menu : name and funv
    char *name;
    void (*fun)();
};

void toggle_debug_mode()
{
    if (debug_mode == 0)
    {
        debug_mode = 1;
        fprintf(stderr, "Debug flag now on\n");
    }
    else
    {
        debug_mode = 0;
        fprintf(stderr, "Debug flag now off\n");
    }
}
void set_file_name()
{

    printf("Enter file name: ");
    if (fgets(file_name, sizeof(file_name), stdin) != NULL)
    {
        // Remove newline character if present
        size_t len = strlen(file_name);
        if (len > 0 && file_name[len - 1] == '\n')
        {
            file_name[len - 1] = '\0';
        }
        if (debug_mode)
        {
            fprintf(stderr, "Debug: file name set to '%s'\n", file_name);
        }
    }
}
void set_unit_size() { printf("Not implemented yet\n"); }
void load_into_memory() { printf("Not implemented yet\n"); }
void toggle_display_mode() { printf("Not implemented yet\n"); }
void memory_display() { printf("Not implemented yet\n"); }
void save_into_file() { printf("Not implemented yet\n"); }
void memory_modify() { printf("Not implemented yet\n"); }
void quit() { printf("Not implemented yet\n"); }

struct fun_desc menu[] = {
    {"Toggle <D>ebug Mode", toggle_debug_mode},
    {"Set <F>ile Name", set_file_name},
    {"Set <U>nit Size", set_unit_size},
    {"<L>oad Into Memory", load_into_memory},
    {"<T>oggle Display Mode", toggle_display_mode},
    {"<M>emory Display", memory_display},
    {"<S>ave Into File", save_into_file},
    {"Memory Modif<y>", memory_modify},
    {"<Q>uit", quit},
    {NULL, NULL}};

int main()
{
    char input[256];
    int choice;

    while (1)
    {
        // Print the menu
        printf("Choose action:\n");
        int i = 0;
        for (; menu[i].name != NULL; i++)
        {
            printf("%d- %s\n", i, menu[i].name);
        }
        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("Error reading input. Exiting.\n");
            break;
        }
        choice = atoi(input);

        if (choice > i || choice < 0 || menu[choice].fun == NULL)
        {
            printf("Not in menu \n");
            continue;
        }
        menu[choice].fun();
    }

    return 0;
};