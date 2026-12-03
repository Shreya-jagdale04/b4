#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int visited[MAX];
int parent[MAX];
int n;

// BFS - Finds shortest path
void BFS(int source, int destination)
{
    int queue[MAX];
    int front = 0, rear = 0;
    int found = 0;

    for (int i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    visited[source] = 1;
    queue[rear++] = source;

    printf("\nBFS Traversal: ");

    while (front < rear)
    {
        int current = queue[front++];
        printf("%d ", current);

        if (current == destination)
        {
            found = 1;
            break;
        }

        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (found)
    {
        int path[MAX], count = 0;
        int temp = destination;

        while (temp != -1)
        {
            path[count++] = temp;
            temp = parent[temp];
        }

        printf("\nBFS Evacuation Path: ");

        for (int i = count - 1; i >= 0; i--)
        {
            printf("%d", path[i]);
            if (i > 0)
                printf(" -> ");
        }

        printf("\nNumber of edges: %d\n", count - 1);
    }
    else
    {
        printf("\nNo evacuation path found using BFS.\n");
    }
}

// DFS - Recursive function
int DFS(int current, int destination)
{
    visited[current] = 1;
    printf("%d ", current);

    if (current == destination)
        return 1;

    for (int i = 0; i < n; i++)
    {
        if (graph[current][i] == 1 && !visited[i])
        {
            parent[i] = current;

            if (DFS(i, destination))
                return 1;
        }
    }

    return 0;
}

// Perform DFS
void performDFS(int source, int destination)
{
    for (int i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    printf("\nDFS Traversal: ");

    int found = DFS(source, destination);

    if (found)
    {
        int path[MAX], count = 0;
        int temp = destination;

        while (temp != -1)
        {
            path[count++] = temp;
            temp = parent[temp];
        }

        printf("\nDFS Evacuation Path: ");

        for (int i = count - 1; i >= 0; i--)
        {
            printf("%d", path[i]);
            if (i > 0)
                printf(" -> ");
        }

        printf("\nNumber of edges: %d\n", count - 1);
    }
    else
    {
        printf("\nNo evacuation path found using DFS.\n");
    }
}

int main()
{
    int edges, u, v;
    int source, destination;
    int choice;

    printf("===== CAMPUS EVACUATION SYSTEM =====\n");

    printf("\nEnter number of buildings: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of buildings.\n");
        return 1;
    }

    printf("Enter number of corridors: ");
    scanf("%d", &edges);

    if (edges < 0 || edges > n * (n - 1) / 2)
    {
        printf("Invalid number of corridors.\n");
        return 1;
    }

    printf("\nEnter corridor connections (0 to %d):\n", n - 1);

    for (int i = 0; i < edges; i++)
    {
        scanf("%d %d", &u, &v);

        if (u < 0 || u >= n || v < 0 || v >= n || u == v)
        {
            printf("Invalid connection!\n");
            return 1;
        }

        // Undirected graph (two-way connections)
        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("\nEnter source building: ");
    scanf("%d", &source);

    printf("Enter safe assembly point: ");
    scanf("%d", &destination);

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n)
    {
        printf("Invalid source or destination!\n");
        return 1;
    }

    do
    {
        printf("\n===== MENU =====\n");
        printf("1. BFS Evacuation Route\n");
        printf("2. DFS Evacuation Route\n");
        printf("3. Compare BFS and DFS\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                BFS(source, destination);
                break;

            case 2:
                performDFS(source, destination);
                break;

            case 3:
                printf("\n--- BFS ---\n");
                BFS(source, destination);

                printf("\n--- DFS ---\n");
                performDFS(source, destination);

                printf("\n--- COMPARISON ---\n");
                printf("BFS finds the shortest path.\n");
                printf("DFS does not guarantee the shortest path.\n");
                break;

            case 4:
                printf("\nExiting program.\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}
