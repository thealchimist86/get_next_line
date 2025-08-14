#include "get_next_line.h"
char *get_next_line(int fd){
    static char *after_line = NULL;
    
    char *tmp = malloc(BUFFER_SIZE);
    if(!tmp) return NULL;
    ssize_t stream;
    while((stream = read(fd, tmp, BUFFER_SIZE))>0 || ft_strlen(after_line)!=0){
        char *ret_line;
        tmp[stream]='\0';
        if(after_line!=NULL){
            
            size_t len_afterline = ft_strlen(after_line)+1;
            ret_line = malloc(len_afterline+stream+1);
            ft_memcpy(ret_line, after_line, len_afterline);

            ret_line[len_afterline]='\0';
           
            ft_strlcat(ret_line, tmp, len_afterline+stream);
            ret_line[len_afterline+stream]='\0';
           
            free(after_line);
            after_line = NULL;

        }else{
            
            ret_line = malloc(stream+1);
            ft_memcpy(ret_line, tmp, stream);
            ret_line[stream]='\0';
            
        }
        size_t len_retline = ft_strlen(ret_line);
        
        
        if(have_line(ret_line, len_retline)){
            int nbr_before_line = where_is_line(ret_line);
            char *before_line = malloc(nbr_before_line+1);
            
            int i =0;
            while(i<nbr_before_line){
                before_line[i]=ret_line[i];
                i++;
            }
            before_line[i]='\0';
            len_retline-=i;

            size_t j = 0;
            after_line = malloc(len_retline+1);
            while(j<len_retline){
               
                after_line[j]=ret_line[i];
               
                i++;
                j++;
            }
            after_line[j]='\0';
            
            return before_line;

        }else{
            after_line = malloc(len_retline+1);
            ft_memcpy(after_line, ret_line, len_retline+1);
            
            free(ret_line);
        }
    }
    return NULL;

}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Usage: %s <fichier>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0)
    {
        perror("open");
        return 1;
    }

    for (int i = 0; i < 30; i++)
    {
        char *line = get_next_line(fd);
        if (!line)
            break;
        
        printf("Sortie fonction pour %d : %s", i, line); // \n déjà présent
        
        free(line);
    }

    close(fd);
    return 0;
}
