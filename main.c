#include <stdbool.h> 
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <errno.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <uuid/uuid.h>
#include <time.h>
#include <dirent.h>
#include <string.h>
#include "libft.h"
#include "ft_printf.h"
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>

//need to handle -lar
//and -l -a -r
//at the same time
typedef struct args {
	bool	l_flag;
	bool	a_flag;
	bool	r_flag;
	bool	R_flag;
	bool	t_flag;
}	t_args;

typedef struct s_dir {
	struct stat	*sp;
	struct dirent	*dp;
	struct	s_dir	*next;
}	t_dir;

char	*build_string(struct stat *sp) {
	char	*tmp;

	tmp = ft_calloc(sizeof(char), 12);
	if (tmp == NULL)
		return NULL;
	ft_memset(tmp, '-', 11);
	if (tmp == NULL)
		return NULL;
	if (S_IFDIR & sp->st_mode)
		tmp[0] = 'd';
	if (S_IRUSR & sp->st_mode)
		tmp[1] = 'r';
	if (S_IWUSR & sp->st_mode)
		tmp[2] = 'w';
	if (S_IXUSR & sp->st_mode) 
		tmp[3] = 'x';
	if (S_IROTH & sp->st_mode)
		tmp[4] = 'r';
	if (S_IWOTH & sp->st_mode)
		tmp[5] = 'w';
	if (S_IXOTH & sp->st_mode)
		tmp[6] = 'x';
	if (S_IRGRP & sp->st_mode)
		tmp[7] = 'r';
	if (S_IWGRP & sp->st_mode)
		tmp[8] = 'w';
	if (S_IXGRP & sp->st_mode)
		tmp[9] = 'x';
	tmp[10] = '@';
	return tmp;
}

int	print_l(struct dirent *dp, struct stat *sp) {
	(void) dp;
	struct group *grp;
	struct passwd *pswd;
	struct stat	*lp;
	char	**bits;
	char	*time_bit;
	char	*buf = ft_calloc(PATH_MAX, 1);
	char	*l;
	char	 *premissinons;

	premissinons = build_string(sp);
	if (premissinons == NULL)
		return 1;
	lp = ft_calloc(sizeof(struct stat), 1);
	if (lp == NULL)
		return 1;
	if (lstat(dp->d_name, lp) < 0) {
		perror(strerror(errno));
		printf("LSTAT ERROR!!! %s\n", dp->d_name);
		return 1;
	}
	if (S_ISLNK(lp->st_mode) == 1) {

		ssize_t	x = readlink(dp->d_name, buf, (sizeof(buf) - 1));
		buf[x] = '\0';
		//printf("BUF: %s\n", buf);
		//buff just has the sstuff that the link points to
		//ft_strjoin(dp->d_name, buf);
	}

	grp = getgrgid(sp->st_gid);
	pswd = getpwuid(sp->st_uid);
	l = ctime(&sp->st_mtime);
	//%jd, (intmax_t) sp->st_size, 
	bits = ft_split(l, ' ');
	if (bits == NULL)
		return 1;
	time_bit = ft_calloc(sizeof(char), 6);
	if (time_bit == NULL)
		return 1;
	ft_memmove(time_bit, bits[3], 5);

	ft_printf("%s %d %s %s %d %s %s %s %s", premissinons, sp->st_nlink, pswd->pw_name, grp->gr_name, sp->st_size, bits[2], bits[1], time_bit, dp->d_name);
	if (ft_strlen(buf) > 0)
		ft_printf(" -> %s", buf);
	ft_printf("\n");
	return 0;
}

bool	skip_dop_doubble_dot(char  *dirname) {
	if ((dirname[0] == '.' && dirname[1] == '\0') || (dirname[1] == '.' && dirname[2] == '\0'))
		return true;
	return false;
}

/*
	struct stat	*sp;
	struct dirent	*dp;
*/
t_dir	*ft_newdirlst(struct stat *sp, struct dirent *dp) {
	t_dir	*tmp;

	tmp = ft_malloc(sizeof(t_list));
	if (tmp == NULL)
		return (NULL);
	tmp->dp = sp;
	tmp->sp = dp;
	tmp->next = NULL;
	return (tmp);
}

int	read_in_the_whole_dir() {
	DIR *dirp;
	d_dir	*head;

	//so here we just loop over the dir and we will build a list over path
	dirp = opendir(path);
	if (dirp == NULL)
		return (1);
	dp = ft_calloc(sizeof(struct dirent), 1);
	if (dp == NULL) {
		closedir(dirp);
		return (1);
	}

	sp = ft_calloc(sizeof(struct stat), 1);
	if (sp == NULL) {
		free(dp);
		closedir(dirp);
		return (1);
	}

	dp = readdir(dirp);
	if (dp == NULL) {
		closedir(dirp);
		free(dp);
		return 1;
	}
	if (stat(dp->d_name, sp)) {
		perror(strerror(errno));
		ft_printf("2 STAT ERROR!!! %s\n", dp->d_name);
		closedir(dirp);
		free(dp);
		free(sp);
		return 1;
	}
	head = ft_newdirlst(dp, sp);
	return (0);
}

int	read_read(char *path, t_args x) {
	while (head != NULL) {
		//dp = readdir(dirp);
		if (!(path[0] == '.' && path[1] == '\0')) {
			char *tmp4 = ft_strjoin(path, "/");
			if (tmp4 == NULL) {
				//close the dirs
				return 1;
			}
			char *tmp3 = ft_strjoin(tmp4, dp->d_name);
			if (tmp3 == NULL) {
				//close the dirs
				return 1;
			}
			if (stat(tmp3, sp) < 0) {
				//close the dirs
				perror(strerror(errno));
				printf("1 STAT ERROR!!! %s\n", dp->d_name);
				//exit
			}
			free(tmp4);
			free(tmp3);
		//aizmirsu domu sim laikam ja local dir .?
		} else {
		}
		if (S_IFDIR & sp->st_mode && x.R_flag) {
			if (!x.a_flag && dp->d_name[0] == '.') {
				free(sp);
				dp = readdir(dirp);
				//if faill
				continue ;
			}
			char *tmp = ft_strjoin(path, "/");
			if (tmp == NULL) {
				//free close the dirs
				return 1;
			}
			//who will free all this memmory after return 1; ha?
			char *tmp2 = ft_strjoin(tmp, dp->d_name);
			if (tmp2 == NULL) {
				//free close the dirs
				return 1;
			}
			//ft_printf("going to %s\n", tmp2);
			ft_printf("\n%s:\n",tmp2);
			print_new_line = false;
			read_read(tmp2, x);
			free(tmp);
			free(tmp2);
			//push to stack?
		}
		//
		//why .?
		if (!(!x.a_flag && dp->d_name[0] == '.')) {
			if (x.l_flag) {
				//in case we have a link
				if (print_l(dp, sp))
					return 1;
			} else {
				//is it possible to sort here?
				ft_printf("%s\t", dp->d_name);
				print_new_line = true;
			}
		}
		free(sp);
		dp = readdir(dirp);
		if (dp == NULL) {
			return (1);
		}
		//if faill
	}
	closedir(dirp);
	if (print_new_line == true || dp == NULL)
		ft_printf("\n");
	return 0;
}

bool	is_path_given(char **argv) {
	int	index = 1;

	while (argv[index]) {
		if (argv[index][0] != '-')
			return false;
		index++;
	}
	return true;
}

int	user_input(char **argv, t_dir *dir_data) {
	int	index = 1;
	bool	path;
	t_args arguments;

	(void)dir_data;
	path = is_path_given(argv);
	while (argv[index]) {
		if (argv[index][0] == '-') {
			if (ft_strchr(argv[index], 't'))
				arguments.t_flag = true;
			if (ft_strchr(argv[index], 'r'))
				arguments.r_flag = true;
			if (ft_strchr(argv[index], 'a'))
				arguments.a_flag = true;
			if (ft_strchr(argv[index], 'l'))
				arguments.l_flag = true;
			if (ft_strchr(argv[index], 'R')) {
				index = 2;
				arguments.R_flag = true;
				if (path)
					return read_read(".", arguments);
				while (argv[index]) {
					return read_read(argv[index], arguments);
					//how does this work? :D
					index++;
				}
			}
		} else
			return read_read(argv[index], arguments);
		index++;
	}
	if (path)
		return read_read(".", arguments);
	return 0;
}

int	main(int argc, char **argv) {
	(void)argc;
	t_dir	*dir_data;

	dir_data = ft_calloc(sizeof(struct s_dir), 1);
	if (dir_data == NULL)
		return 1;
	dir_data->next = NULL;
	user_input(argv, dir_data);
	return (0);
}
