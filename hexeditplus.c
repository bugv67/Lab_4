// part 0b
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//    Global Variables
char debug_mode = 0;          // 0  off, 1  on
char display_mode = 0;        // 0  hexadecimal (off), 1 decimal (on)
char file_name[128] = "";     // empty string init
int unit_size = 1;            // default size is 1
unsigned char mem_buf[10000]; // memory buffer
size_t mem_count = 0;         // counts how many bytes are loaded

struct fun_desc
{
    char *name;
    char key;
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
void set_unit_size()
{
    char input[256];
    printf("Enter unit size (1, 2, or 4): ");
    if (fgets(input, 256, stdin) != NULL)
    {
        int size = atoi(input);
        if (size == 1 || size == 2 || size == 4)
        {
            unit_size = size;
            if (debug_mode)
            {
                fprintf(stderr, "Debug: set size to %d\n", unit_size);
            }
        }
        else
        {
            printf("Invalid unit size. Must be 1, 2, or 4.\n");
        }
    }
    else
    {
        printf("Invalid input. Please enter a number.\n");
    }
}
void load_into_memory()
{
    if (file_name[0] == '\0') // empty?
    {
        printf("Error: file name is empty. Please set a file name first.\n");
        return;
    }

    FILE *file = fopen(file_name, "rb");
    if (file == NULL)
    {
        printf("Error: cannot open file...\n");
        return;
    }

    fprintf(stderr, "Please enter <location> <length>\n");

    int location, length;
    char input[256];
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%x %d", &location, &length);

    if (debug_mode)
    {
        fprintf(stderr, "Debug: file name: '%s', location: %x, length: %d\n", file_name, location, length);
    }

    fseek(file, location, SEEK_SET);
    fread(mem_buf, unit_size, length, file);
    fclose(file);

    printf("Loaded %d units into memory\n", length);
}
void toggle_display_mode()
{
    if (display_mode == 0)
    {
        display_mode = 1;
        printf("Decimal display flag now on, decimal representation\n");
    }
    else
    {
        display_mode = 0;
        printf("Decimal display flag now off, hexadecimal representation\n");
    }
}
void memory_display()
{
    char input[256];
    int addr, length;

    printf("Enter address and length\n");
    if (fgets(input, sizeof(input), stdin) == NULL)
        return;

    if (sscanf(input, "%x %d", &addr, &length) != 2)
    {
        printf("Invalid input. Please enter <address> in hex and <length> in decimal.\n");
        return;
    }

    void *ptr = (addr == 0) ? (void *)mem_buf : (void *)addr;

    static char *hex_formats[] = {"%#hhx\n", "%#hx\n", "No such unit", "%#x\n"};
    static char *dec_formats[] = {"%#hhd\n", "%#hd\n", "No such unit", "%#d\n"};

    // headline
    if (display_mode == 1)
    {
        printf("Decimal\n=======\n");
    }
    else
    {
        printf("Hexadecimal\n===========\n");
    }

    for (int i = 0; i < length; i++)
    {
        int val = 0;
        // getting the value according to the unit size
        if (unit_size == 1)
        {
            val = ((unsigned char *)ptr)[i];
        }
        else if (unit_size == 2)
        {
            val = ((unsigned short *)ptr)[i];
        }
        else if (unit_size == 4)
        {
            val = ((unsigned int *)ptr)[i];
        }
        else
        {
            printf("Invalid unit size\n");
            return;
        }

        // print the value according to the display mode
        if (display_mode == 1)
        {
            printf(dec_formats[unit_size - 1], val);
        }
        else
        {
            printf(hex_formats[unit_size - 1], val);
        }
    }
}
void save_into_file()
{ // basically the same as load into memory
    // but in reverse, and with an option to choose the source (mem_buf or an address)
    char input[256];
    int add, location, length;

    if (file_name[0] == '\0')
    {
        printf("Error: file name is empty. Please set a file name first.\n");
        return;
    }

    FILE *file = fopen(file_name, "r+b");
    if (file == NULL)
    {
        printf("Error: cannot open file for writing...\n");
        return;
    }

    // how much to read and from where
    printf("Please enter <source-address> <target-location> <length>\n");
    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        fclose(file);
        return;
    }

    if (sscanf(input, "%x %x %d", &add, &location, &length) != 3)
    {
        printf("Invalid input.\n");
        fclose(file);
        return;
    }

    if (debug_mode)
    {
        fprintf(stderr, "Debug: file name: '%s', source_addr: %x, target_loc: %x, length: %d\n",
                file_name, add, location, length);
    }

    fseek(file, 0, SEEK_END);     // juping to the end
    long file_size = ftell(file); // get the size

    if (location > file_size)
    {
        printf("Error: target location is too big.\n");
        fclose(file);
        return;
    }
    // ptr to the source data
    void *src_ptr;
    if (add == 0)
    {
        src_ptr = (void *)mem_buf;
    }
    else
    {
        src_ptr = (void *)add;
    }

    // jumping to the point and writing
    fseek(file, location, SEEK_SET);
    fwrite(src_ptr, unit_size, length, file);

    fclose(file);
}
void memory_modify()
{
    char input[256];
    int location, val;

    printf("Please enter <location> <val>\n");
    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        return;
    }

    if (sscanf(input, "%x %x", &location, &val) != 2)
    {
        printf("Invalid input.\n");
        return;
    }

    if (debug_mode)
    {
        fprintf(stderr, "Debug: location: %x, val: %x\n", location, val);
    }
    // check if the location is valid and not out of bounds
    if (location < 0 || location + unit_size > 10000)
    {
        printf("Error: location out of bounds.\n");
        return;
    }
    //  ptr == (generic pionter) location  because can be char or int
    void *ptr = (void *)(mem_buf + location);
    if (unit_size == 1)
    { // accesing the memory(ptr casting)
        unsigned char *char_ptr = (unsigned char *)ptr;
        unsigned char char_val = (unsigned char)val;
        *char_ptr = char_val;
    }
    else if (unit_size == 2)
    {
        unsigned short *short_ptr = (unsigned short *)ptr;
        unsigned short short_val = (unsigned short)val;
        *short_ptr = short_val;
    }
    else if (unit_size == 4)
    {
        unsigned int *int_ptr = (unsigned int *)ptr;
        unsigned int int_val = (unsigned int)val;
        *int_ptr = int_val;
    }
    else
    {
        printf("Invalid unit size\n");
    }
}
void quit()
{
    if (debug_mode)
    {
        fprintf(stderr, "quitting\n");
    }
    exit(0);
}

struct fun_desc menu[] = {
    {"Toggle <D>ebug Mode", 'D', toggle_debug_mode}, // done
    {"Set <F>ile Name", 'F', set_file_name},         // done
    {"Set <U>nit Size", 'U', set_unit_size},
    {"<L>oad Into Memory", 'L', load_into_memory},
    {"<T>oggle Display Mode", 'T', toggle_display_mode},
    {"<M>emory Display", 'M', memory_display},
    {"<S>ave Into File", 'S', save_into_file},
    {"Memory Modif<y>", 'Y', memory_modify},
    {"<Q>uit", 'Q', quit},
    {NULL, NULL}};

int main()
{
    char input[256];
    int choice;

    while (1)
    {
        // Print the menu
        printf("Choose action:\n");
        for (int i = 0; menu[i].name != NULL; i++)
        {
            printf("%s\n", menu[i].name);
        }

        // get input
        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("Error reading input. Exiting.\n");
            break;
        }

        char choice = input[0];
        // if had nothing
        if (choice == '\n')
        {
            continue;
        }

        int found = 0;

        for (int i = 0; menu[i].name != NULL; i++)
        {
            if (menu[i].key == choice)
            {
                menu[i].fun(); // start the function
                found = 1;
                break;
            }
        }

        //
        if (!found)
        {
            printf("Not in menu \n");
        }

        printf("\n");
    }

    return 0;
};