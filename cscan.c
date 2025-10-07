#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, head, i, j, total = 0, temp;
    int disk[50];  // Request queue
    int seek_seq[50]; // Sequence of head movement

    printf("Enter the number of disk requests: ");
    scanf("%d", &n);

    printf("Enter the disk requests: ");
    for(i = 0; i < n; i++)
        scanf("%d", &disk[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter maximum cylinder number: ");
    int max_cyl;
    scanf("%d", &max_cyl);

    // Separate requests into two parts
    int left[50], right[50], l = 0, r = 0;

    for(i = 0; i < n; i++) {
        if(disk[i] < head)
            left[l++] = disk[i];
        else
            right[r++] = disk[i];
    }

    // Add end points
    right[r++] = max_cyl; // Go to the end
    left[l++] = 0;        // Wrap-around

    // Sort left and right arrays
    for(i = 0; i < r-1; i++)
        for(j = i+1; j < r; j++)
            if(right[i] > right[j]) {
                temp = right[i];
                right[i] = right[j];
                right[j] = temp;
            }

    for(i = 0; i < l-1; i++)
        for(j = i+1; j < l; j++)
            if(left[i] > left[j]) {
                temp = left[i];
                left[i] = left[j];
                left[j] = temp;
            }

    int seek_index = 0;

    // Service requests on the right
    for(i = 0; i < r; i++) {
        seek_seq[seek_index++] = right[i];
        total += abs(head - right[i]);
        head = right[i];
    }

    // Jump to beginning (0)
    head = 0;

    // Service requests on the left
    for(i = 0; i < l; i++) {
        seek_seq[seek_index++] = left[i];
        total += abs(head - left[i]);
        head = left[i];
    }

    // Print results
    printf("Seek Sequence: ");
    for(i = 0; i < seek_index; i++)
        printf("%d ", seek_seq[i]);

    printf("\nTotal Seek Time = %d\n", total);

    return 0;
}
