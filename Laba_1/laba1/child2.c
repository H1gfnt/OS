#include <unistd.h>
#include <ctype.h>

int main() {
    char buffer[1024];
    ssize_t bytes_read;
    
    while ((bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer))) > 0) {
        for (ssize_t i = 0; i < bytes_read; i++) {
            if ((isspace(buffer[i])) && (buffer[i] != '\n')) {
                buffer[i] = '_';
            }
        }
                        
        write(STDOUT_FILENO, buffer, bytes_read);
    }
    
    return 0;
}
