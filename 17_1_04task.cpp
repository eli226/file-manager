#include <stdio.h>
#include "os_file.h"
#include <string.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct Node
{
    char *name;
    int is_file;
    int size;
    Node *parent;
    Node *children;
    Node *neighbor;
} Node;

int total_size = 0;
int free_size = 0;
Node *root = NULL;
Node *current_dir = NULL;

void build_path(char *dst, Node *node)
{
    if (node == NULL)
        return;
    if (node == root)
    {
        strcat(dst, "/");
        return;
    }
    build_path(dst, node->parent);
    strcat(dst, node->name);
    if (node != current_dir)
        strcat(dst, "/");
}
void destroy_node(Node *node)
{
    if (node == NULL)
        return;
    Node *child = node->children;
    while (child)
    {
        Node *next = child->neighbor;
        destroy_node(child);
        child = next;
    }
    free(node->name);
    free(node);
}
Node *find_child(Node *node, char *name)
{
    char *tmp = name;
    Node *child = node->children;
    while (child != NULL)
    {
        if (strcmp(child->name, tmp) == 0)
            return child;
        else
            child = child->neighbor;
    }
    return NULL;
}
Node *parsePath(const char *path)
{
    if (root == NULL || path == NULL)
        return NULL;
    Node *tmp;
    Node *start;
    const char *pos;

    if (path[0] == '/')
    {
        start = root;
        pos = path + 1;
    }
    else
    {
        start = current_dir;
        pos = path;
    }
    while (*pos != '\0')
    {
        const char *slash = strchr(pos, '/');
        size_t len = (slash != NULL) ? (slash - pos) : strlen(pos);
        if (len > 33)
            return NULL;

        char *token = (char *)malloc(len + 1);
        if (!token)
            return NULL;
        strncpy(token, pos, len);
        token[len] = '\0';

        if (strcmp(token, ".") == 0)
        {
            free(token);
            if (slash == NULL)
                break;
            pos = slash + 1;
        }
        else if (strcmp(token, "..") == 0)
        {
            free(token);
            if (!start->parent)
                return NULL;
            start = start->parent;
            if (slash == NULL)
                return start;
            pos = slash + 1;
        }
        else
        {
            tmp = find_child(start, token);
            free(token);
            if (tmp == NULL)
                return NULL;
            start = tmp;
            if (slash == NULL)
                break;
            pos = slash + 1;
        }
    }
    return start;
}
Node *parsePathForCreate(const char *path, char **name)
{
    if (root == NULL || path == NULL || name == NULL)
        return NULL;

    *name = NULL;

    Node *start;
    const char *pos;

    if (path[0] == '/')
    {
        start = root;
        pos = path + 1;
    }
    else
    {
        start = current_dir;
        pos = path;
    }

    while (*pos != '\0')
    {
        const char *slash = strchr(pos, '/');
        size_t len = slash ? (size_t)(slash - pos) : strlen(pos);

        if (len == 0 || len > 33)
            return NULL;

        char *token = (char *)malloc(len + 1);
        if (token == NULL)
            return NULL;

        memcpy(token, pos, len);
        token[len] = '\0';

        if (strcmp(token, ".") == 0)
        {
            free(token);
            if (slash == NULL)
                return NULL;
            pos = slash + 1;
            continue;
        }

        if (strcmp(token, "..") == 0)
        {
            free(token);
            if (start->parent == NULL)
                return NULL;
            start = start->parent;
            if (slash == NULL)
                return NULL;
            pos = slash + 1;
            continue;
        }

        Node *child = find_child(start, token);

        if (!slash)
        {
            if (child != NULL)
            {
                free(token);
                return NULL;
            }
            *name = token;
            return start;
        }

        if (child == NULL || child->is_file)
        {
            free(token);
            return NULL;
        }

        free(token);
        start = child;
        pos = slash + 1;
    }

    return NULL;
}
Node *parsePathForList(Node *node, const char *path)
{
    if (node == NULL || path == NULL)
        return NULL;
    Node *tmp;
    Node *start = node;
    const char *pos = path;

    while (*pos != '\0')
    {
        const char *slash = strchr(pos, '/');
        size_t len = (slash != NULL) ? (slash - pos) : strlen(pos);
        if (len > 33)
            return NULL;

        char *token = (char *)malloc(len + 1);
        if (!token)
            return NULL;
        strncpy(token, pos, len);
        token[len] = '\0';

        if (strcmp(token, ".") == 0)
        {
            free(token);
            if (slash == NULL)
                break;
            pos = slash + 1;
        }
        else if (strcmp(token, "..") == 0)
        {
            free(token);
            if (!start->parent)
                return NULL;
            start = start->parent;
            if (slash == NULL)
                return start;
            pos = slash + 1;
        }
        else
        {
            tmp = find_child(start, token);
            free(token);
            if (tmp == NULL)
                return NULL;
            start = tmp;
            if (slash == NULL)
                break;
            pos = slash + 1;
        }
    }
    return start;
}

int my_create(int disk_size)
{
    if (root != NULL)
        return 0;

    total_size = disk_size;
    free_size = disk_size;

    root = (Node *)malloc(sizeof(Node));
    root->name = strdup("/");
    root->is_file = 0;
    root->size = 0;
    root->parent = NULL;
    root->children = NULL;
    root->neighbor = NULL;
    current_dir = root;

    return 1;
}
int create_dir(const char *path)
{
    char *name = NULL;
    Node *node = parsePathForCreate(path, &name);
    if (node == NULL || name == NULL)
        return 0;
    if (node->is_file) {
        free(name);
        return 0;
    }

    Node *newDir = (Node *)malloc(sizeof(Node));
    if (newDir)
    {
        newDir->name = strdup(name);
        newDir->is_file = 0;
        newDir->size = 0;
        newDir->parent = node;
        newDir->children = NULL;
        newDir->neighbor = NULL;
        if (node->children == NULL)
            node->children = newDir;
        else
        {
            Node *step = node->children;
            Node *prev = NULL;

            while (step != NULL)
            {
                int flag = strcmp(newDir->name, step->name);
                if (flag > 0)
                {
                    prev = step;
                    step = step->neighbor;
                    continue;
                }
                else if (flag < 0)
                {
                    break;
                }
                else
                {
                    free(newDir);
                    free(name);
                    return 0;
                }
            }
            if (prev == NULL)
            {
                newDir->neighbor = node->children;
                node->children = newDir;
            }
            else
            {
                newDir->neighbor = step;
                prev->neighbor = newDir;
            }
        }
    }
    free(name);
    return 1;
}
int create_file(const char *path, int file_size)
{
    char *name = NULL;
    Node *node = parsePathForCreate(path, &name);
    if (node == NULL || name == NULL)
        return 0;
    if (node->is_file) {
        free(name);
        return 0;
    }
    if (file_size > free_size) {
        free(name);
        return 0;
    }

    Node *newFile = (Node *)malloc(sizeof(Node));
    if (newFile)
    {
        newFile->name = strdup(name);
        newFile->is_file = 1;
        newFile->size = file_size;
        newFile->parent = node;
        newFile->children = NULL;
        newFile->neighbor = NULL;
        if (node->children == NULL)
            node->children = newFile;
        else
        {
            Node *step = node->children;
            Node *prev = NULL;

            while (step != NULL)
            {
                int flag = strcmp(newFile->name, step->name);
                if (flag > 0)
                {
                    prev = step;
                    step = step->neighbor;
                    continue;
                }
                else if (flag < 0)
                {
                    break;
                }
                else
                {
                    free(newFile);
                    free(name);
                    return 0;
                }
            }
            if (prev == NULL)
            {
                newFile->neighbor = node->children;
                node->children = newFile;
            }
            else
            {
                newFile->neighbor = step;
                prev->neighbor = newFile;
            }
        }
    }
    free_size -= file_size;
    free(name);
    return 1;
}
int change_dir(const char *path)
{
    Node *node = parsePath(path);
    if (node == NULL)
        return 0;
    if (node->is_file)
        return 0;
    current_dir = node;
    return 1;
}
int my_destroy()
{
    if (root == NULL)
        return 0;
    destroy_node(root);
    root = NULL;
    current_dir = NULL;
    return 1;
}
void my_get_cur_dir(char *dst)
{
    if (dst == NULL)
        return;
    Node *node = current_dir;
    dst[0] = '\0';
    build_path(dst, node);
}
int remove(const char *path, int recursive)
{
    Node *node = parsePath(path);
    if (node == NULL || node == root)
        return 0;

    Node *tmp = current_dir;
    while (tmp)
    {
        if (tmp == node)
        {
            current_dir = root;
            break;
        }
        tmp = tmp->parent;
    }
    Node *parent = node->parent;
    Node *prev = NULL;
    Node *curr = parent->children;
    while (curr && curr != node)
    {
        prev = curr;
        curr = curr->neighbor;
    }
    if (recursive == 0)
    {
        if (node->children)
            return 0;

        if (prev)
            prev->neighbor = node->neighbor;
        else
            parent->children = node->neighbor;

        if (node->is_file)
            free_size += node->size;

        node->neighbor = NULL;
        node->parent = NULL;

        free(node->name);
        free(node);
        return 1;
    }
    if (recursive == 1)
    {
        if (prev)
            prev->neighbor = node->neighbor;
        else
            parent->children = node->neighbor;

        node->neighbor = NULL;
        node->parent = NULL;

        destroy_node(node);
        return 1;
    }

    return 0;
}
int PatternWithoutStar(const char *path)
{
    Node *node = parsePath(path);
    if (node == NULL)
        return 0;

    printf("%s\n", node->name);
    return 1;
}
int patternCmpWithStar(const char *pattern, char *name)
{
    const char *prefix, *sufix;
    size_t len_prefix, len_sufix;
    const char *star = strchr(pattern, '*');
    size_t len_name = strlen(name);
    len_prefix = star - pattern;
    prefix = pattern;
    sufix = star + 1;
    len_sufix = strlen(sufix);

    if ((len_prefix + len_sufix) > strlen(name))
        return 0;
    if (strncmp(name, prefix, len_prefix) != 0)
        return 0;
    if (strncmp(name + (len_name - len_sufix), sufix, len_sufix) != 0)
        return 0;
    return 1;
}
void printDir(Node *dir, int dir_first)
{
    if (dir == NULL) return;
    if (dir_first == 0)
    {
        for (Node *c = dir->children; c; c = c->neighbor)
            printf("%s\n", c->name);
        return;
    }
    for (Node *c = dir->children; c; c = c->neighbor)
        if (!c->is_file) printf("%s\n", c->name);
    for (Node *c = dir->children; c; c = c->neighbor)
        if (c->is_file) printf("%s\n", c->name);
}
void printPath(const char *prepath, const char *name)
{
    if (prepath == NULL || prepath[0] == '\0')
    {
        printf("%s", name);
        return;
    }
    size_t L = strlen(prepath);
    if (L > 0 && prepath[L - 1] == '/')
        printf("%s%s", prepath, name);
    else
        printf("%s/%s", prepath, name);
}
int list(const char *path, int dir_first)
{
    if (root == NULL || path == NULL) return 0;

    const char *star = strchr(path, '*');

    if (star == NULL)
    {
        Node *node = parsePath(path);
        if (node == NULL) return 0;

        if (node->is_file)
        {
            printf("%s\n\n", path);
        }
        else
        {
            printf("%s:\n", path);
            printDir(node, dir_first);
            printf("\n");
        }
        return 1;
    }

    const char *pos = star;
    while (pos > path && *(pos - 1) != '/')
        pos--;

    size_t len_prepath = (pos > path) ? (size_t)(pos - path) : 0;

    char *prepath = NULL;
    Node *base = NULL;

    if (len_prepath > 0)
    {
        prepath = (char *)malloc(len_prepath + 1);
        if (!prepath) return 0;
        memcpy(prepath, path, len_prepath);
        prepath[len_prepath] = '\0';

        base = parsePath(prepath);
        if (base == NULL)
        {
            free(prepath);
            return 0;
        }
    }
    else
    {
        base = (path[0] == '/') ? root : current_dir;
    }

    const char *slash = strchr(pos, '/');
    size_t len_pattern = slash ? (size_t)(slash - pos) : strlen(pos);

    char *pattern = (char *)malloc(len_pattern + 1);
    if (!pattern)
    {
        free(prepath);
        return 0;
    }
    memcpy(pattern, pos, len_pattern);
    pattern[len_pattern] = '\0';

    const char *tail = slash ? (slash + 1) : NULL;

    for (Node *child = base->children; child; child = child->neighbor)
    {
        if (!patternCmpWithStar(pattern, child->name))
            continue;

        Node *target = child;
        if (tail != NULL)
        {
            target = parsePathForList(child, tail);
            if (target == NULL) continue;
        }

        if (target->is_file)
        {
            if (tail == NULL)
            {
                printPath(prepath, child->name);
                printf("\n\n");
            }
            else
            {
                printf("%s\n\n", path);
            }
        }
        else
        {
            printPath(prepath, child->name);
            printf(":\n");
            printDir(target, dir_first);
            printf("\n");
        }
    }

    free(pattern);
    free(prepath);
    return 1;
}

void setup_file_manager(file_manager_t *fm)
{
    fm->create = my_create;
    fm->create_dir = create_dir;
    fm->destroy = my_destroy;
    fm->create_file = create_file;
    fm->get_cur_dir = my_get_cur_dir;
    fm->change_dir = change_dir;
    fm->remove = remove;
    fm->list = list;
}