#include<stdio.h>
#include<stdlib.h>
int addByValue(int a,int b)
{
    int res;
    res=a+b;
    return res;
}
void swapByReference(int*a,int*b)
{
    int temp;
    temp=*a;
    *a=*b;
    *b=temp;
}   
int main( )
{
    int a,b,res;
    int*ptr;
    int*arr;
    int n,i,sum;
    printf("Enter the frist number:");
    scanf("%d",&a);
    printf("Enter the second number:");
    scanf("%d",&b);
    ptr=&a;
    printf("\nPointer Demonstration:");
    printf("\nValue of a=%d",*ptr);
    printf("\nAddress of a=%p",(void*)ptr);
    res=addByValue(a,b);
    printf("\n\nCall by value:");
    printf("\nSum=%d",res);
    swapByReference(&a,&b);
    printf("\n\nCall by Reference:");
    printf("\nAfter swapping, first number=%d",a);
    printf("\nAfter swapping, second number=%d",b);
    printf("\n\nDynamic Memoery Allocationj");
    printf("\nEnter the number of elemnts:");
    scanf("%d",&n); 
    arr=(int*)malloc(n*sizeof(int));
    if(arr==NULL)
    {   
        printf("Memoery allocation failed.");
        return 0;
    }
    printf("Enter %d elements:\n",n);
    for(i=0;i<n;i++)
    {
        scanf("%d",&arr[i]);
    }
    sum=0;
    for(i=0;i<n;i++)
    {
        sum=sum+arr[i];
    }
    printf("Sum of dynamically allocated array=%d",sum);
    free(arr);
    return 0;
}                
    
                                                                                                                             
