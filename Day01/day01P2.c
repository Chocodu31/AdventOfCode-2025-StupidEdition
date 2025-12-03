#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

/* P2 -> I just added a pointer to the value answer so everytime it hit 0, the thing go CLICK */

typedef struct s_LinkedElement {
	int value;
	struct s_LinkedElement* previous;
	struct s_LinkedElement* next;
} LinkedElement;

LinkedElement* list_create(void) {
	LinkedElement* l;
	l = malloc(sizeof(LinkedElement));
    l->value=0;
	l->previous = l;
	l->next = l;
	return l;
}

LinkedElement* list_push_front(LinkedElement* l, int v) {
	LinkedElement* e = malloc(sizeof(LinkedElement));
	e->value = v;
	e->next = l;
	e->previous = e->next->previous;
	e->previous->next = e;
	e->next->previous = e;
	return l;
}

LinkedElement* list_dial_rotateR(LinkedElement* l, int n, int* answer) {
	//printf("[RIGHT DIAL ROTATE]\n\tSTARTED AT %d\n", l->value);
	for(int i = 0; i<n; i++) {
		l = l->next;
        if (l->value == 0) (*answer)++;
	}
	//printf("\tFINISHED AT %d\n", l->value);
	return l;
}

LinkedElement* list_dial_rotateL(LinkedElement* l, int n, int* answer) {
	//printf("[LEFT DIAL ROTATE]\n\tSTARTED AT %d\n", l->value);
	for(int i = 0; i<n; i++) {
		l = l->previous;
        if (l->value == 0) (*answer)++;
	}
	//printf("\tFINISHED AT %d\n", l->value);
	return l;
}

int main(int argc, char const *argv[])
{
    // LINKED LIST SETUP //
    LinkedElement *l = list_create();
    for(int i = 1; i<100; i++) {
        l = list_push_front(l,i);
    }
    int ANSWER = 0;
	l=list_dial_rotateR(l,50,&ANSWER);
    // LINKED LIST SETUP //

    // FILE SETUP //
    FILE *f = fopen("input.txt", "r");
    char direction;
    int number_of_rotation;
    char ligne[512];
    ANSWER = 0;
    // FILE SETUP //

    while (fgets(ligne, sizeof(ligne), f)) {
        sscanf(ligne, "%c%d", &direction, &number_of_rotation);
        if (direction == 'L') {
            l = list_dial_rotateL(l,number_of_rotation,&ANSWER);
        } else if (direction == 'R') {
            l = list_dial_rotateR(l,number_of_rotation,&ANSWER);
        }
    }

    printf("Answer : %d\n", ANSWER);

    fclose(f);
    return 0;
}

