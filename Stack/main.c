#include <stdio.h>
#include <stdlib.h>

typedef struct Stack
{
    int size;
    int top;
    int *pList;
} Stack;

typedef struct StackLinked
{
    int value;
    struct StackLinked *pNext;
}   StackLinked;

typedef struct StackLinkedChar
{
    char value;
    struct StackLinked *pNext;
}   StackLinkedChar;

int isEmpty(struct Stack *pStack)
{
    if(pStack->top == -1) 
    {
        return 1;
    }
    return 0;
}

int isFull(struct Stack *pStack)
{
    if(pStack->top == (pStack->size - 1))
    {
        return 1;
    }
    return 0;
}

int getTop(struct Stack *pStack)
{
    if(isEmpty(pStack))
    {
        return -1;
    }
    return pStack->pList[pStack->top];
}

void push(struct Stack *pStack, int value)
{
    if(isFull(pStack)) 
    {
        printf("\n Stack overflow - full");
        return 0;
    }
    pStack->top++;
    pStack->pList[pStack->top] = value;
}

int pop(struct Stack *pStack)
{
    if(isEmpty(pStack))
    {
        printf("\n Stack underflow - empty");
        return 0;
    }
    int valueToPop = pStack->pList[pStack->top];
    pStack->top--;
    return valueToPop;
}

int peek(struct Stack *pStack, int position)
{
    if(isEmpty(pStack))
    {
        return 0;
    }
    int index = pStack->top - position + 1;
    if(index < 0)
    {
        printf("Invalid position");
        return -1;
    }
    return pStack->pList[index];
}

void create(struct Stack *pStack)
{
    printf("Size:");
    scanf("%d", &pStack->size);
    pStack->top = -1;
    pStack->pList = (int *) malloc(pStack->size * sizeof(int));
}

void display(struct Stack stack)
{
    printf("\n");
    for(int i = stack.top; i >= 0; i--)
    {
        printf(" %d", stack.pList[i]);
    }
    printf("\n");
}
// -----------------------------------------------------------------------

int isEmptyL(struct StackLinked *pStack)
{
    if(pStack != NULL) return 0;
    return 1;
}

int isFullL(struct StackLinked *pStack)
{
    struct StackLinked *pNewNode = (struct StackLinked *) malloc(sizeof(struct StackLinked));
    int node;
    if(pNewNode != NULL) node = 1;
    else node = 0;
    free(pNewNode);
    return node;
}

void pushL(struct StackLinked **pStack, int value)
{
    struct StackLinked *pNewNode = (struct StackLinked *) malloc(sizeof(struct StackLinked));

    pNewNode->value = value;
    pNewNode->pNext = *pStack;
    (*pStack) = pNewNode;
}

int popL(struct StackLinked **pStack)
{
    if(*pStack == NULL)
    {
        return -1;
    }
    struct StackLinked *pNode;
    pNode = *pStack;
    *pStack = (*pStack)->pNext;
    int value = pNode->value;
    free(pNode);
    return value;
}

int peekL(struct StackLinked *pStack, int position)
{
    struct StackLinked *pNode = pStack;
    for(int i = 0; pNode != NULL && i < position -1; i++)
    {
        pNode = pNode->pNext;
    }

    if(pNode == NULL)
    {
        printf("Invalid node");
        return -1;
    }

    return pNode->value;
}

void displayL(struct StackLinked *pStack)
{
    printf("\n");
    struct StackLinked *pHead = pStack;
    while(pHead != NULL)
    {
        printf(" %d", pHead->value);
        pHead = pHead->pNext;
    }
}

//--------------------------------------------------------
int popLC(struct StackLinkedChar **pStack)
{
    if(*pStack == NULL)
    {
        return -1;
    }
    struct StackLinkedChar *pNode;
    pNode = *pStack;
    *pStack = (*pStack)->pNext;
    int value = pNode->value;
    free(pNode);
    return value;
}

void pushLC(struct StackLinkedChar **pStack, char value)
{
    struct StackLinkedChar *pNewNode = (struct StackLinkedChar *) malloc(sizeof(struct StackLinkedChar));
    pNewNode->value = value;
    pNewNode->pNext = *pStack;
    (*pStack) = pNewNode;
}

int isMatchingParenthesis(char *pChars)
{
    int i;
    struct StackLinkedChar *pStack = NULL;

    for(i = 0; pChars[i] != '\0'; i++)
    {
        if(pChars[i] == '(')
            pushLC(&pStack, pChars[i]);
        else if(pChars[i] == ')')
        {
            if(pStack == NULL) return 0;
            popLC(&pStack);
        }
    }

    if(pStack == NULL) return 1;
    return 0;
}

//-----------------------------------------------
int isOperand(char value)
{
    if(value == '+' || value == '-' || value == '*' || value == '/' || value == '(' || value == ')' || value == '^')
    {
        return 0;
    }
    return 1;
}

int getPrecedence(char value)
{
    if(value == '+' || value == '-')
    {
        return 1;
    }
    else if(value == '*' || value == '/')
    {
        return 2;
    }
    else return 0;

}

char getTopLC(struct StackLinkedChar *pStack)
{
    if(pStack == NULL) return '\0';
    
    return pStack->value;
}

int isEmptyLC(struct StackLinkedChar *pStack)
{
    if(pStack != NULL) return 0;
    return 1;
}

char * convert(char * infix)
{
    struct StackLinkedChar *pStack = NULL;

    int length, i = 0 , j = 0;
    for(length = 0; infix[length] != '\0'; length++) {}
    char * postfix = (char *) malloc(sizeof(char) * (length + 2));

    while(infix[i] != '\0')
    {
        if(isOperand(infix[i]))
        {
            postfix[j++] = infix[i++];
            continue;
        }
        if(getPrecedence(infix[i]) > getPrecedence(getTopLC(pStack)))
        {
            pushLC(&pStack, infix[i++]);
        }
        else
        {
            if(pStack == NULL)
            {
                postfix[j++] = infix[i++];
            }
            else
            {
                postfix[j++] = popLC(&pStack);
            }
        }
    }
    while(!isEmptyLC(pStack))
    {
        postfix[j++] = popLC(&pStack);
    }
    postfix[j] = '\0';
    return postfix;
}

int getAssociativityPrecedenceOutStack(char value)
{
    if(value == '+' || value == '-')
    {
        return 1;
    }
    if(value == '*' || value == '/')
    {
        return 3;
    }
    if(value == '^')
    {
        return 6;
    }
    if(value == '(')
    {
        return 7;
    }
    if(value == ')')
    {
        return 0;
    }
}

int getAssociativityPrecedenceInStack(char value)
{
    if(value == '+' || value == '-')
    {
        return 2;
    }
    if(value == '*' || value == '/')
    {
        return 4;
    }
    if(value == '^')
    {
        return 5;
    }
    if(value == '(')
    {
        return 0;
    }
}

char * convertWithAssociativity(char * infix)
{
    struct StackLinkedChar *pStack = NULL;

    int length, i = 0 , j = 0;
    for(length = 0; infix[length] != '\0'; length++) {}
    char * postfix = (char *) malloc(sizeof(char) * (length + 2));

    while(infix[i] != '\0')
    {
        if(isOperand(infix[i]))
        {
            postfix[j++] = infix[i++];
            continue;
        }
        if(getAssociativityPrecedenceOutStack(infix[i]) > getAssociativityPrecedenceInStack(getTopLC(pStack)))
        {
            pushLC(&pStack, infix[i++]);
            continue;
        }
        if(getAssociativityPrecedenceOutStack(infix[i++]) == 0)
        {
            char charAtTop;
            int precedenceTopInStack;
            do{
                precedenceTopInStack = getAssociativityPrecedenceInStack(getTopLC(pStack));
                charAtTop = popLC(&pStack);
                if(precedenceTopInStack != 0) 
                {
                    postfix[j++] = charAtTop;
                }
            } while(precedenceTopInStack != 0);
            continue;
        }
        if(pStack == NULL)
        {
            postfix[j++] = infix[i++];
        }
        else
        {
            pushLC(&pStack, infix[i++]);
        }
    }
    while(!isEmptyLC(pStack))
    {
        postfix[j++] = popLC(&pStack);
    }
    postfix[j] = '\0';
    return postfix;
}

int evaluate(char * postfix)
{
    struct StackLinkedChar *pStack = NULL;
    int i, x1, x2, result;

    for(i = 0; postfix[i] != '\0'; i++)
    {
        if(isOperand(postfix[i]))
        {
            pushL(&pStack, postfix[i]-'0');
            continue;
        }
        else
        {
            x2 = popL(&pStack);
            x1 = popL(&pStack);
            switch(postfix[i])
            {
                case '+': 
                    result = x1 + x2;
                    pushL(&pStack, result);
                    break;
                case '-': 
                    result = x1 - x2;
                    pushL(&pStack, result);
                    break;
                case '*': 
                    result = x1 * x2;
                    pushL(&pStack, result);
                    break;
                case '/': 
                    result = x1 / x2;
                    pushL(&pStack, result);
                    break;
            }
        }
    }

    return popL(&pStack);
}

int main()
{
    struct Stack stack;

    create(&stack);

    push(&stack, 1);
    push(&stack, 2);
    push(&stack, 3);

    display(stack);

    struct StackLinked *pStackL = NULL;
    //struct StackLinked *pStackL = (struct StackLinked *) malloc(sizeof(struct StackLinked));
    //pStackL->value = 1;
    //pStackL->pNext = NULL;

    pushL(&pStackL, 1);
    pushL(&pStackL, 2);
    displayL(pStackL);
    popL(&pStackL);
    displayL(pStackL);

    char *pChars = "((a+b)*(c-d)";
    printf("\n Is matching: %d", isMatchingParenthesis(pChars) );
    char *pChars2 = "{([a+b]*([c-d])/e}";

    //--------------------------------------------

    char *pInfix = "a+b*c";
    printf("\n Postfix: %s", convert(pInfix) );
    
    char *pInfix2 = "((a+b)*c)-d^e^f";
    printf("\n Postfix Associativity: %s", convertWithAssociativity(pInfix2) );
    
    char *pInfix3 = "35*62/+4-";
    printf("\n Evaluation: %d", evaluate(pInfix3) );

    return 0;
}
