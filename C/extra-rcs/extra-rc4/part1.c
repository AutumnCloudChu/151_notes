#include <stdio.h>
#include <stdlib.h>

#define LINE_MAX 512
#define EXF exit(EXIT_FAILURE)

typedef struct {
    int chunks;      /* segments not placed yet                       */
    int *full;       /* original length of every segment, never edits  */
    int *length;     /* remaining length of every segment              */
    int *design;     /* 1 = amber, -1 = wire, 0 = still undecided      */
    int design_len;  /* cell design_len is a -1 sentinel               */
} design;

/* ---------- small helpers ---------- */

static void *xalloc(void *ptr)
{
    if (ptr == NULL) {
        fputs("Out of memory.\n", stderr);
        EXF;
    }
    return ptr;
}

/* Read one non blank line and strip CR/LF. Returns 0 at end of file. */
static int read_line(FILE *fid, char *buf)
{
    while (fgets(buf, LINE_MAX, fid) != NULL) {
        int n = 0;
        while (buf[n] != '\0' && buf[n] != '\n' && buf[n] != '\r') {
            n++;
        }
        buf[n] = '\0';
        if (n > 0) {
            return 1;
        }
    }
    return 0;
}

/* Collect every non negative integer written on one line. */
static int parse_ints(const char *s, int *out, int max)
{
    int n = 0;
    while (*s != '\0') {
        if (*s >= '0' && *s <= '9') {
            int value = 0;
            while (*s >= '0' && *s <= '9') {
                value = value * 10 + (*s - '0');
                s++;
            }
            if (n < max) {
                out[n] = value;
                n++;
            }
        } else {
            s++;
        }
    }
    return n;
}

/* 'o' -> 1, '-' -> -1, '.' -> 0 */
static void parse_pattern(const char *s, int *out, int max)
{
    int n = 0;
    while (*s != '\0' && n < max) {
        if (*s == 'o') {
            out[n] = 1;
        } else if (*s == '-') {
            out[n] = -1;
        } else {
            out[n] = 0;
        }
        n++;
        s++;
    }
}

/* ---------- design handling ---------- */

static design read_design(FILE *fid)
{
    char buf[LINE_MAX];
    int first[1];
    design d;
    int len = 0;

    d.chunks = 0;
    d.full = NULL;
    d.length = NULL;
    d.design = NULL;
    d.design_len = 0;

    /* line 1: how many segments */
    if (read_line(fid, buf) == 0 || parse_ints(buf, first, 1) != 1) {
        EXF;
    }
    d.chunks = first[0];
    if (d.chunks < 1) {
        EXF;
    }

    d.full = xalloc(calloc((size_t)d.chunks, sizeof *d.full));
    d.length = xalloc(calloc((size_t)d.chunks, sizeof *d.length));

    /* line 2: the length of every segment */
    if (read_line(fid, buf) == 0 || parse_ints(buf, d.length, d.chunks) != d.chunks) {
        EXF;
    }
    for (int i = 0; i < d.chunks; i++) {
        if (d.length[i] < 1) {
            EXF;
        }
        d.full[i] = d.length[i];
    }

    /* line 3: the pattern itself */
    if (read_line(fid, buf) == 0) {
        EXF;
    }
    while (buf[len] != '\0') {
        len++;
    }
    if (len < 1) {
        EXF;
    }
    d.design = xalloc(calloc((size_t)len + 1, sizeof *d.design));
    parse_pattern(buf, d.design, len);
    d.design[len] = -1;         /* sentinel: nothing to the right of the pattern */
    d.design_len = len;

    return d;
}

static design clone_design(const design *src)
{
    design d;

    d.chunks = src->chunks;
    d.design_len = src->design_len;
    d.full = xalloc(malloc((size_t)src->chunks * sizeof *d.full));
    d.length = xalloc(malloc((size_t)src->chunks * sizeof *d.length));
    d.design = xalloc(malloc(((size_t)src->design_len + 1) * sizeof *d.design));

    for (int i = 0; i < src->chunks; i++) {
        d.full[i] = src->full[i];
        d.length[i] = src->length[i];
    }
    for (int i = 0; i <= src->design_len; i++) {
        d.design[i] = src->design[i];
    }
    return d;
}

static void free_design(design *d)
{
    free(d->full);
    free(d->length);
    free(d->design);
    d->full = NULL;
    d->length = NULL;
    d->design = NULL;
}

/* ---------- legality ---------- */

/* demo: 1 = try amber, -1 = try wire. This function only reads. */
static int is_legal(const design *d, int demo)
{
    int p = d->design_len - 1;
    int k = d->chunks - 1;
    int right = 0;

    if (p < 0 || d->chunks <= 0 || d->design[p] != 0) {
        return 0;
    }
    right = d->design[p + 1];

    if (demo == -1) {
        /* a wire may not cut a run that has not filled its segment yet */
        if (right == 1 && d->length[k] != 0) {
            return 0;
        }
        return 1;
    }

    if (right == 1) {
        /* keep growing the run on the right */
        return d->length[k] > 0;
    }
    if (d->length[k] == 0) {
        /* the segment is complete, so a fresh one must be started */
        return d->chunks >= 2;
    }
    /* a fresh segment has to be untouched, otherwise it was cut short */
    return d->length[k] == d->full[k];
}

/* ---------- counting ---------- */

/* Owns d and releases it before returning. */
static void count(design d, int *cnt)
{
    int idx = d.design_len - 1;

    /* walk left over every cell that is already decided */
    while (idx >= 0 && d.design[idx] != 0) {
        if (d.design[idx] == -1) {
            if (d.design[idx + 1] == 1 && d.length[d.chunks - 1] != 0) {
                goto done;      /* a wire cutting an unfinished run */
            }
        } else {
            if (d.design[idx + 1] != 1 && d.length[d.chunks - 1] == 0) {
                d.chunks--;
            }
            if (d.chunks <= 0) {
                goto done;      /* more amber than there are segments */
            }
            d.length[d.chunks - 1]--;
            if (d.length[d.chunks - 1] < 0) {
                goto done;      /* a run longer than its segment */
            }
        }
        idx--;
    }
    d.design_len = idx + 1;

    if (d.chunks == 1 && d.length[0] == 0) {
        /* every segment is placed, so no forced amber may be left behind */
        for (int i = 0; i <= idx; i++) {
            if (d.design[i] == 1) {
                goto done;
            }
        }
        (*cnt)++;
        goto done;
    }
    if (idx < 0) {
        goto done;              /* cells ran out before the segments did */
    }

    for (int demo = 1; demo >= -1; demo -= 2) {
        if (is_legal(&d, demo) != 0) {
            design branch = clone_design(&d);
            branch.design[branch.design_len - 1] = demo;
            count(branch, cnt);
        }
    }

done:
    free_design(&d);
}

/* ---------- main ---------- */

int main(int argc, char **argv)
{
    const char *path = "extra-rc-4-digital-notepad.txt";
    FILE *fid = NULL;
    char buf[LINE_MAX];
    int num = 0;
    design *designs = NULL;
    long long total = 0;

    if (argc > 1) {
        path = argv[1];
    }

    fid = fopen(path, "r");
    if (fid == NULL) {
        perror(path);
        return EXIT_FAILURE;
    }

    if (read_line(fid, buf) == 0 || parse_ints(buf, &num, 1) != 1 || num < 1) {
        EXF;
    }

    designs = xalloc(calloc((size_t)num, sizeof *designs));
    for (int i = 0; i < num; i++) {
        designs[i] = read_design(fid);
    }
    (void)fclose(fid);

    for (int i = 0; i < num; i++) {
        int cnt = 0;
        design root = clone_design(&designs[i]);

        count(root, &cnt);
        printf("design %d: %d segments, %d cells -> %d possibilities\n",
               i + 1, designs[i].chunks, designs[i].design_len, cnt);
        total += cnt;
        free_design(&designs[i]);
    }
    free(designs);

    printf("total: %lld\n", total);
    return EXIT_SUCCESS;
}
