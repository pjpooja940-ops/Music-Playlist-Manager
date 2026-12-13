
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Node
{
    char song[50];
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;
struct Node *current = NULL;

// Add a song
void addSong()
{
    struct Node *newNode;
    newNode = (struct Node *)malloc(sizeof(struct Node));

    printf("Enter song name: ");
    scanf(" %[^\n]", newNode->song);

    newNode->prev = NULL;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
        current = newNode;
    }
    else
    {
        struct Node *temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
        newNode->prev = temp;
    }

    printf("Song added successfully!\n");
}

// Delete a song
void deleteSong()
{
    char name[50];
    struct Node *temp = head;

    if (head == NULL)
    {
        printf("Playlist is empty!\n");
        return;
    }

    printf("Enter song name to delete: ");
    scanf(" %[^\n]", name);

    while (temp != NULL && strcmp(temp->song, name) != 0)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Song not found!\n");
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    if (current == temp)
    {
        current = temp->next ? temp->next : temp->prev;
    }

    free(temp);
    printf("Song deleted successfully!\n");
}

// Play next song
void nextSong()
{
    if (current == NULL)
        printf("Playlist is empty!\n");
    else if (current->next == NULL)
        printf("No next song available!\n");
    else
    {
        current = current->next;
        printf("Now playing: %s\n", current->song);
    }
}

// Play previous song
void previousSong()
{
    if (current == NULL)
        printf("Playlist is empty!\n");
    else if (current->prev == NULL)
        printf("No previous song available!\n");
    else
    {
        current = current->prev;
        printf("Now playing: %s\n", current->song);
    }
}

// Display playlist
void displayPlaylist()
{
    struct Node *temp = head;

    if (head == NULL)
    {
        printf("Playlist is empty!\n");
        return;
    }

    printf("\n--- Music Playlist ---\n");

    while (temp != NULL)
    {
        if (temp == current)
            printf("-> %s (Now Playing)\n", temp->song);
        else
            printf("   %s\n", temp->song);

        temp = temp->next;
    }
}

// Shuffle playlist
void shufflePlaylist()
{
    struct Node *temp;
    int count = 0, i, j, k;
    char songs[100][50];
    char swap[50];

    temp = head;

    while (temp != NULL && count < 100)
    {
        strcpy(songs[count], temp->song);
        count++;
        temp = temp->next;
    }

    if (count < 2)
    {
        printf("Not enough songs to shuffle!\n");
        return;
    }

    srand(time(NULL));

    for (i = count - 1; i > 0; i--)
    {
        j = rand() % (i + 1);

        strcpy(swap, songs[i]);
        strcpy(songs[i], songs[j]);
        strcpy(songs[j], swap);
    }

    temp = head;
    for (k = 0; k < count; k++)
    {
        strcpy(temp->song, songs[k]);
        temp = temp->next;
    }

    current = head;
    printf("Playlist shuffled successfully!\n");
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== MUSIC PLAYLIST MANAGER =====\n");
        printf("1. Add Song\n");
        printf("2. Delete Song\n");
        printf("3. Next Song\n");
        printf("4. Previous Song\n");
        printf("5. Display Playlist\n");
        printf("6. Shuffle Playlist\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addSong();
                break;

            case 2:
                deleteSong();
                break;

            case 3:
                nextSong();
                break;

            case 4:
                previousSong();
                break;

            case 5:
                displayPlaylist();
                break;

            case 6:
                shufflePlaylist();
                break;

            case 7:
                printf("Exiting Music Playlist Manager.\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
