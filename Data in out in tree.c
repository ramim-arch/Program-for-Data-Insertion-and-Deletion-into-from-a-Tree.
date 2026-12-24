#include<stdio.h>
#include<stdlib.h>
struct Node
{
    int data;
    struct Node *left,*right;
};
struct Node* insert(struct Node *r,int v)
{
    if(r==NULL)
    {
        r=malloc(sizeof(struct Node));
        if(r==NULL)
            return NULL;
        r->data=v;
        r->left=r->right=NULL;
    }
    else if(v<r->data)
        r->left=insert(r->left,v);
    else if(v>r->data)
        r->right=insert(r->right,v);
    return r;
}
struct Node* del(struct Node *r,int v)
{
    struct Node *t;
    if(r==NULL)
        return NULL;
    if(v<r->data)
        r->left=del(r->left,v);
    else if(v>r->data)
        r->right=del(r->right,v);
    else
    {
        if(r->left==NULL)
        {
            t=r->right;
            free(r);
            return t;
        }
        if(r->right==NULL)
        {
            t=r->left;
            free(r);
            return t;
        }
        t=r->right;
        while(t->left!=NULL)
            t=t->left;
        r->data=t->data;
        r->right=del(r->right,t->data);
    }
    return r;
}
void display(struct Node *r)
{
    if(r!=NULL)
    {
        display(r->left);
        printf("%d ",r->data);
        display(r->right);
    }
}
void freeTree(struct Node *r)
{
    if(r!=NULL)
    {
        freeTree(r->left);
        freeTree(r->right);
        free(r);
    }
}
int main()
{
    struct Node *root=NULL;
    int ch,v;
    while(1)
    {
        printf("\n1. INSERT\n2. DELETE\n3. DISPLAY\n4. EXIT\n");
        printf("Enter choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d",&v);
                root=insert(root,v);
                printf("Insertion completed!");
                break;
            case 2:
                printf("Enter value to delete: ");
                scanf("%d",&v);
                root=del(root,v);
                printf("Deletion completed!");
                break;
            case 3:
                printf("Tree elements: ");
                if(root==NULL)
                    printf("Tree is empty!");
                else
                    display(root);
                break;
            case 4:
                freeTree(root);
                return 0;
            default:
                printf("Invalid choice!");
        }
    }
}
