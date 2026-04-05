// ========================
// Library yang digunakan
// ========================
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    // Inisialisasi variabel PID	
    pid_t pid2, pid3, pid4, pid5;
   // Menampilkan P1 sebagai parent
    printf("P1 (Parent) -> PID: %d\n", getpid());

    // P1 membuat P2 
    pid2 = fork();

    if (pid2 < 0) {
        perror("Fork gagal");
        return 1;
    }
    // Percabangan parent dan child
    if (pid2 == 0) {
        // Child → P2
        printf("P2 -> PID: %d, Parent: %d\n", getpid(), getppid());
    } else {
        // Masih di P1
        // P1 membuat P3
        pid3 = fork();

        if (pid3 < 0) {
            perror("Fork gagal");
            return 1;
        }

        if (pid3 == 0) {
            // Child  P3
            printf("P3 -> PID: %d, Parent: %d\n", getpid(), getppid());

            // P3 membuat P4
            pid4 = fork();

            if (pid4 < 0) {
                perror("Fork gagal");
                return 1;
            }

            if (pid4 == 0) {
                // Child P4
                printf("P4 -> PID: %d, Parent: %d\n", getpid(), getppid());
            } else {
	    // tunggu P4
                wait(NULL); 

                // P3 membuat P5
                pid5 = fork();

                if (pid5 == 0) {
                    // Child P5
                    printf("P5 -> PID: %d, Parent: %d\n", getpid(), getppid());
                }
	    // tunggu P5
                wait(NULL); 
            }
        }
        // tunggu P2 atau P3
        wait(NULL); 
    }

    return 0;
}
