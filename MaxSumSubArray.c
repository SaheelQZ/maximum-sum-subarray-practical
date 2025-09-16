#include<stdio.h>
#include<limits.h>

int max(int a, int b){
    return (a > b) ? a : b;
}

int maxof3(int a, int b, int c){
    return max(max(a, b), c);
}

int maxCrossSum(int arr[], int low, int mid, int high, int constraint){
    int sum = 0;
    int Left = INT_MIN;

    for(int i = mid; i >= low; i--){
        sum += arr[i];
        if(sum <= constraint && sum > Left){
            Left = sum;
        }
    }

    sum = 0;
    int Right = INT_MIN;

    for(int i = mid + 1; i <= high; i++){
        sum += arr[i];
        if(sum <= constraint && sum > Right){
            Right = sum;
        }
    }
    
    if(Left == INT_MIN || Right == INT_MIN)
        return INT_MIN;
    if(Left == INT_MIN)
        return Right;
    if(Right == INT_MIN)
        return Left;

    return (Left + Right <= constraint) ? (Left + Right) : max(Left, Right);
}

int maxSumSubarray(int arr[], int low, int high, int constraint){
    if(low > high)
        return INT_MIN;

    if(low == high)
        return (arr[low] <= constraint) ? arr[low] : INT_MIN;

    int mid = (low + high) / 2;

    int LSS = maxSumSubarray(arr, low, mid, constraint);
    int RSS = maxSumSubarray(arr, mid + 1, high, constraint);
    int CSS = maxCrossSum(arr, low, mid, high, constraint);

    int Maximum = INT_MIN;
    if(LSS != INT_MIN)
        Maximum = max(Maximum, LSS);
    if(RSS != INT_MIN)
        Maximum = max(Maximum, RSS);
    if(CSS != INT_MIN)
        Maximum = max(Maximum, CSS);

    return Maximum;
}

int main(){
    int n, constraint;

    printf("Enter number of tasks: ");
    scanf("%d", &n);

    if(n <= 0){
        printf("Invalid Array");
        return 0;
    }

    int arr[n];
    printf("Enter number of resources for each task: ");
    for(int i = 0; i < n; i++){
        scanf("%d", &arr[i]);
    }

    printf("Enter resource constraint: ");
    scanf("%d", &constraint);

    if(constraint <= 0){
        printf("Invalid constraint");
        return 0;
    }

    int MSS = maxSumSubarray(arr, 0, n - 1, constraint);

    if(MSS == INT_MIN)
        printf("No valid subarray under the constraint %d",constraint);
    else
        printf("Maximum Subarray Sum = %d", MSS);
        
    return 0;
}