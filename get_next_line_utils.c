#include "get_next_line.h"


int have_line(char *buff, int len_buff){
    for(int i = 0; i<len_buff; i++){
        if(buff[i]=='\n') return TRUE;
    }
    
    return FALSE;

}

int where_is_line(char *buff){
    int pos = 0;
    while(buff[pos]!='\n'){
        pos++;
    }
    return pos+1; // ici on compte le caractère  \n
}

size_t ft_strlcat(char *dest, const char *src, size_t size) {
    size_t len_dest = 0, len_src = 0, i = 0;
    char *cp_dest = dest;
    const char *cp_src = src;

    while (len_dest < size && *cp_dest) {
        len_dest++;
        cp_dest++;
    }
    while (*cp_src) {
        len_src++;
        cp_src++;
    }

    if (len_dest >= size) {
        return size + len_src;
    }
    while (len_dest + i < size - 1 && src[i]) {
        dest[len_dest + i] = src[i];
        i++;
    }
    dest[len_dest + i] = '\0';

    return len_dest + len_src;
}

char *ft_strncpy(char *dest, const char *src, size_t n)
{
    char *cp_dest = dest;
    size_t i = 0;

    while (i < n && *src != '\0')
    {
        *cp_dest++ = *src++;
        i++;
    }
    while (i < n)
    {
        *cp_dest++ = '\0';
        i++;
    }
    return dest;
}

char *ft_strdup(const char *s){
    int len_s = ft_strlen(s);
    char *c_s = malloc(sizeof(char)*(len_s+1));
    if(!c_s) return NULL;
    ft_memcpy(c_s, s, len_s+1);
    return c_s;
}

int ft_strlen(const char *str){
    int len=0;
    while(*str){
        len++;
        str++;
    }
    return len;
}
void *ft_memcpy(void *dest, const void *src, size_t n){
    unsigned char *pt_dest = (unsigned char*)dest;
    const unsigned char *pt_src = (const unsigned char*)src;
    if(dest==src) return dest;
    while(n--){
        *pt_dest = *pt_src;
        pt_dest++;
        pt_src++;
    }
    return dest;
}

static int count_words(const char *s, char c) {
    int count = 0;
    int in_word = 0;
    while (*s) {
        if (*s != c && !in_word) {
            in_word = 1;
            count++;
        } else if (*s == c) {
            in_word = 0;
        }
        s++;
    }
    return count;
}

static int word_len(const char *s, char c) {
    int len = 0;
    while (s[len] && s[len] != c)
        len++;
    return len;
}

char **ft_split(char const *s, char c) {
    if (!s) return NULL;
    
    int words = count_words(s, c);
    char **ret = malloc(sizeof(char *) * (words + 1));
    if (!ret) return NULL;

    int i = 0;
    while (i < words) {
        while (*s == c)
            s++;  // skip separators
        int len = word_len(s, c);
        ret[i] = malloc(sizeof(char) * (len + 1));
        if (!ret[i]) {
            // en cas d'erreur malloc, free ce qui a été alloué avant
            while (i-- > 0) free(ret[i]);
            free(ret);
            return NULL;
        }
        for (int j = 0; j < len; j++)
            ret[i][j] = s[j];
        ret[i][len] = '\0';
        s += len;
        i++;
    }
    ret[words] = NULL;
    return ret;
}
