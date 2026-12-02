#include <pthread.h>

#include "letter_count.h"

/** Returns 0 for 'a' through 25 for 'z', or -1 for any other character */
static int letter_to_index(char c) {
    if (c < 'a' || c > 'z')
        return -1;
    return c - 'a';
}

void count_letters_unthreaded(int *counts, char *letters, int num_chars) {
    for (int i = 0; i < num_chars; i++) {
        int index = letter_to_index(letters[i]);
        if (index != -1)
            counts[index]++;
    }
}

/*
 * Splits the input into num_threads parts, starts one thread per part, and
 * waits for all of them to finish.
 *
 * Part 2: create one mutex here with pthread_mutex_init, give every thread a
 * pointer to it (the lock field), and destroy it with pthread_mutex_destroy
 * once no thread can use it anymore.
 */
void count_letters_threaded(int *counts, char *letters, int num_chars, int num_threads) {
    pthread_t threads[num_threads];
    tally_arg args[num_threads];
    pthread_mutex_t lock;
    pthread_mutex_init(&lock, NULL);

    // Each thread gets num_chars / num_threads letters, and the first
    // num_chars % num_threads threads get one extra
    int part_size = num_chars / num_threads;
    int extra = num_chars % num_threads;
    int start = 0;
    for (int i = 0; i < num_threads; i++) {
        int end = start + part_size + (i < extra ? 1 : 0);
        args[i].counts = counts;
        args[i].letters = letters;
        args[i].start = start;
        args[i].end = end;
        args[i].lock = &lock;
        pthread_create(&threads[i], NULL, threaded_tally, &args[i]);
        start = end;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    
    }
    pthread_mutex_destroy(&lock);
}

/*
 * Counts letters[start] up to letters[end - 1] into the shared counts array.
 *
 * Part 1: every thread updates counts with no lock. Run it and see what
 *         happens.
 * Part 2: protect each update to counts with the lock.
 * Part 3: lock less often (see the writeup).
 */
void *threaded_tally(void *argument) {
    tally_arg *arg = argument;
    int local_counts[26] = {0};

    for (int i = arg->start; i < arg->end; i++) {
        int index = letter_to_index(arg->letters[i]);
        if (index != -1)
            local_counts[index]++;
    }

    pthread_mutex_lock(arg->lock);
    for (int i = 0; i < 26; i++) {
        arg->counts[i] += local_counts[i];
    }
    pthread_mutex_unlock(arg->lock);

    return NULL;
}
