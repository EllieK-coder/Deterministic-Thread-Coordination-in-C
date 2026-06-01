include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <unistd.h>
// Ορισμός των 3 σημαφόρων για τον έλεγχο της σειράς εκτέλεσης
sem_t sem1, sem2, sem3;
// Thread 1: Αναλαμβάνει να τυπώσει το "What A "
void* print_what_a(void* arg) {
while(1) {
sem_wait(&sem1); // Περιμένει να ανοίξει ο sem1 (αρχικά ανοιχτός)
printf("What A ");
fflush(stdout); // Αναγκάζει το σύστημα να εμφανίσει το κείμενο αμέσως στην οθόνη
sleep(1); // Μικρή καθυστέρηση 1 δευτερολέπτου
sem_post(&sem2); // Ανοίγει τον sem2 για να πάρει σειρά το Thread 2
} // Η αγκύλη μεταφέρθηκε εδώ ώστε να περιλαμβάνει όλες τις εντολές στο loop
}
// Thread 2: Αναλαμβάνει να τυπώσει το "Wonderful "
void* print_wonderful(void* arg) {
while(1) {
sem_wait(&sem2); // Περιμένει πότε θα τον ανοίξει το Thread 1
printf("Wonderful ");
fflush(stdout);
sleep(1);
sem_post(&sem3); // Ανοίγει τον sem3 για να πάρει σειρά το Thread 3
}
}
// Thread 3: Αναλαμβάνει να τυπώσει το "World! "
void* print_world(void* arg) {
while(1) {
sem_wait(&sem3); // Περιμένει πότε θα τον ανοίξει το Thread 2
printf("World! ");
fflush(stdout);
sleep(1);
sem_post(&sem1); // Ανοίγει ξανά τον sem1 για να ξαναρχίσει ο κύκλος από το Thread 1
}
}
int main() {
pthread_t t1, t2, t3;
/* Αρχικοποίηση των σημαφόρων:
Ο sem1 αρχικοποιείται με 1 (δηλαδή είναι "πράσινος" για να ξεκινήσει πρώτος).
Ο sem2 και ο sem3 αρχικοποιούνται με 0 (δηλαδή είναι "κόκκινοι" και περιμένουν).
*/
sem_init(&sem1, 0, 1);
sem_init(&sem2, 0, 0);
sem_init(&sem3, 0, 0);
// Δημιουργία και εκκίνηση των 3 νημάτων (threads)
pthread_create(&t1, NULL, print_what_a, NULL);
pthread_create(&t2, NULL, print_wonderful, NULL);
pthread_create(&t3, NULL, print_world, NULL);
// Αναμονή των νημάτων (επειδή έχουν while(1) θα τρέχουν μέχρι να πατήσουμε Ctrl+C)
pthread_join(t1, NULL);
pthread_join(t2, NULL);
pthread_join(t3, NULL);
// Καταστροφή των σημαφόρων και αποδέσμευση πόρων
sem_destroy(&sem1);
sem_destroy(&sem2);
sem_destroy(&sem3);
return 0;
}
