#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <errno.h>




atomic_bool g_done = false;

static int g_input_fd = STDIN_FILENO;
static int g_output_fd = STDOUT_FILENO;


void *worker_thread(void *arg){
	unsigned char buf[BUFSIZ];

	while(true){
		ssize_t n_read = read(g_input_fd, buf, sizeof buf);

		if (n_read == 0){
			break;
		}else if (n_read == -1){
			if(errno == EINTR){
				continue;
			}
			perror("Not Read");
			goto done;
		}
		ssize_t offset = 0;
		while(offset < n_read){
			ssize_t n_write = write(g_output_fd, buf + offset, n_read - offset);

			if (n_write == -1){
				if(errno == EINTR){
					continue;
				}
				perror("write");
				goto done;
			}
			offset += n_write;
			break;

		}
	}
done:
	atomic_store(&g_done, true);
	return NULL;
}


void render_progress(){
	printf("Still going!!!!\n");
}


int main(){


	// begin thread
	pthread_t worker;
	int err = pthread_create(&worker, NULL, worker_thread, NULL);


	if(err != 0){
		perror("pthread create");
		return EXIT_FAILURE;
	}


	while(!atomic_load(&g_done)){
		sleep(1);
		render_progress();

	}

	render_progress();

	err = pthread_join(worker, NULL);
	if(err != 0){
		perror("Join main thread!!");
		return EXIT_FAILURE;
	}

	printf("BUFSIZ = %d\n", BUFSIZ);
	return EXIT_SUCCESS;
}
