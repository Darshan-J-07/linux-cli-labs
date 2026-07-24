#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[20];
};

int main() {
    int fd = open("employees.dat", O_CREAT | O_RDWR, 0600);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    struct Employee emp1 = {101, "Alice"};
    struct Employee emp2 = {102, "Bob"};
    write(fd, &emp1, sizeof(struct Employee));
    write(fd, &emp2, sizeof(struct Employee));

    struct Employee updated_emp1 = {101, "Alice_Smith"};
    lseek(fd, 0, SEEK_SET); 
    write(fd, &updated_emp1, sizeof(struct Employee));

    struct Employee read_emp;
    lseek(fd, sizeof(struct Employee), SEEK_SET); 
    read(fd, &read_emp, sizeof(struct Employee));
    
    printf("Retrieved Employee ID: %d, Name: %s\n", read_emp.id, read_emp.name);

    close(fd);
    return 0;
}