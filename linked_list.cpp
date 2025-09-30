#include <stdio.h>
#include <iostream>
#include <cstring>

struct node
{
    node *next, *prev;
    char text[1000];
};

struct alphabet_lists
{
    char letter;
    node* head;
};

void add_node(node** head, node* new_node){
    node* current = *head;

    //If linked list is empty
    if (!current) {

        //Sets new node as the head
        *head = new_node;
        new_node->next = NULL;
        new_node->prev = NULL;
    }
    //If linked list is not empty
    else {

        //Finds the last node in the linked list
        while (current->next != NULL) {
            current = current->next;
        }

        //Sets new_node's next to null and prev to the current last node
        new_node->next = NULL;
        new_node->prev = current;

        //Sets current's next to the new_node and 
        current->next = new_node;
    }

}

void print_list(node* head){
    node* current = head;

    while (current != NULL){
        std::cout << current->text << std::endl;
        node *temp = current;
        current = current->next;
        delete(temp);
    }
}

int main() {

    std::cout << ("Type a word and press enter\nType 'print' to print all words you typed in alphabetic order\n");

    //allocates 28 spaces of memory for alphabet lists and sets them all to NULL
    alphabet_lists* alph[28];
    for (int i = 0; i < 28; i++){
        alph[i] = NULL;
    }

    //Continue allowing users to enter words until they type 'print'
    while (true) {
        //creates new node and sets text to what user inputs
        node* new_node = new node;
        fgets(new_node->text, sizeof(new_node->text), stdin);

        //gets rid of the last \n and replaces with null
        int len = strlen(new_node->text);
        if (len > 0 && new_node->text[len - 1] == '\n') {
            new_node->text[len - 1] = '\0';
        }

        //if user types 'print', delete the new_node and break out of loop
        if (strcmp(new_node->text, "print") == 0){
            delete(new_node);
            std::cout << "\n\n\n";
            break;
        }

        char letter = new_node->text[0];
        int i = 0;

        //checks if the letter has its own linked list
        while (true) {
            //if alph is empty
            if (alph[i] == NULL) {
                
                alph[i] = new alphabet_lists;
                alph[i]->letter = letter;
                break;

            //if not, make the linked list
            } else if (letter < alph[i]->letter){
                //move every alphabet list from this point up 1 to give room for new letter
                for (int j = 27; j > i; j--){
                    alph[j] = alph[j-1];
                }

                alph[i] = new alphabet_lists;
                alph[i]->letter = letter;
                
                break;
            }

            //if letter does, break from while loop
            if (letter == alph[i]->letter){
                break;
            }

            i++;
        }

        add_node(&alph[i]->head, new_node);
        std::cout << ("Type another word, 'print' to print the linked_list\n");
    }

    int i = 0;
    while (alph[i] != NULL){
        print_list(alph[i]->head);
        delete alph[i];
        alph[i] = NULL;

        i++;
    }

    return 0;
}