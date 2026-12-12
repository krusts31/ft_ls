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

	tmp = malloc(sizeof(t_dir));
	if (tmp == NULL)
		return (NULL);
	tmp->dp = dp;
	tmp->sp = sp;
	tmp->next = NULL;
	return (tmp);
}

t_dir	*ft_dirlstlast(t_dir *lst) {
	if (lst == NULL)
		return (NULL);
	while (lst->next != NULL)
		lst = lst->next;
	return (lst);
}

size_t	ft_dirlstsize(t_dir *lst) {
	size_t	index = 0;

	if (lst == NULL)
		return (index);
	while (lst != NULL) {
		index++;
		lst = lst->next;
	}
	return (index);
}

void	ft_add_back_dirlst(t_dir **lst, t_dir *new) {
	t_dir	*tmp;

	if (new == NULL)
		return ;
	if (*lst == NULL)
		*lst = new;
	else {
		tmp = ft_dirlstlast(*lst);
		tmp->next = new;
	}
}

t_dir	*sort_list(t_dir **lst) {
/*
	this almost sorts it in a way that I need
*/
	t_dir	*current;
	//t_dir	*chosen;
	t_dir	*new_list;
	t_dir	*current_tmp2;

	current = *lst;
	new_list = NULL;
	//chosen = NULL;
	//current_next = *lst;
	//find the smallest then just build a new list.
	//keep looping over a exiting linked list and just insert at the end lets say the next smallest value. //also fucking hard!
	//so then its importatnt to delete node from list
	while (*lst != NULL) {
		size_t	min = 0;
                //size_t  min = UINT_MAX;
		current = *lst;
		ft_printf("hahah\n");
		ft_printf("%d start old list size\n", ft_dirlstsize(*lst));
		ft_printf("%d start new list size\n", ft_dirlstsize(new_list));
		while (current) {
			//if (current_next->next != NULL) {
			//	current_next = current_next->next;
			//} else {
				//break ;
			//}
			//comparsison works
			ft_printf("loop 3\n");
			if ((size_t)current->sp->st_mtime > min) {
				min = current->sp->st_mtime;
			}
			//ft_calloc ?
			//ft_memmove ?
			//if ((long long)current_next->sp->st_mtime > (long long)current->sp->st_mtime) {
				//ft_printf("MORE %s %s", current_next->dp->d_name, ctime(&(current_next->sp->st_mtime)));
				//ft_printf("LESS %s %s", current->dp->d_name, ctime(&(current->sp->st_mtime)));
				
			//}
			current = current->next;
			//} else {
			//	ft_printf("%s\n", current_next->dp->d_name)
			//	ft_printf("I am less%sI am more%s\n", ctime(&(tmp_next->sp->st_mtime)), ctime(&(tmp->sp->st_mtime)));
		}
		//current_prviouse = NULL;
		//print_l = *lst;

		current = *lst;
		current_tmp2 = current;
		if (current == NULL)
			ft_printf("NULL");
		while (current) {
			ft_printf("loop 2\n");
			if ((size_t)current->sp->st_mtime == min) {
				if (new_list == NULL) {
					while ((size_t)current_tmp2->next->sp->st_mtime != min && (size_t)current_tmp2->sp->st_mtime != min)
						current_tmp2 = current_tmp2->next;
					//problem here!
					if (current == current_tmp2) {
						printf("Begnining for the list");
						*lst = current->next; //new list start
						current->next = NULL;
					} //handels end of the list
					else {
						current_tmp2->next = current->next;//should be now should be current->next
					}
					current->next = NULL;
					ft_printf("TMP 1\n");
					new_list = current;
					break ;
				} else {
					if (ft_dirlstsize(*lst) >= 2) {
						printf("heyy\n");
						// 1 2
						if (current_tmp2->next != NULL) {
							while ((size_t)current_tmp2->next->sp->st_mtime != min && (size_t)current_tmp2->sp->st_mtime != min)
								current_tmp2 = current_tmp2->next;//previousec
						}
						//handels begining of the list
						if (current == current_tmp2) {
							printf("Begnining for the list");
							*lst = current->next; //new list start
							current->next = NULL;
						} //handels end of the list
						else if (current->next != NULL) {
							//not end of the list
							printf("daaaamn\n");
							current_tmp2->next = current->next;//should be now should be current->next
							current->next = NULL;
						} else {
							//this means that the items is last in the list
							//we want to set the prviouse next to null
							//add it to the list
							printf("daaaamn 2\n");
							current_tmp2->next = NULL;//should be now should be current->next
						}
						ft_add_back_dirlst(&new_list, current);// problem is in this line
						//while ((size_t)current->sp->st_mtime != min)
						//	current = current->next;//next
					} else {
						current->next = NULL;
						ft_add_back_dirlst(&new_list, current);// problem is in this line
						ft_add_back_dirlst(&new_list, NULL);// problem is in this line
						*lst = NULL;
					}
					break ;
				}
			}
			current = current->next;
		}
	}
	ft_printf("%d end old list size\n", ft_dirlstsize(*lst));
	ft_printf("%d end new list size\n", ft_dirlstsize(new_list));
	ft_printf("noooo 2\n");
	return new_list;
	//if (chosen == NULL) {
	//	new_list = current;
	//}
	//pop from list
	

	//we need to pick the first value
	//set it 
	//then check if the next value is of the existing list is slammer then the current value of new list
	//if so then set it at the front
	//if the value is bigger then we need to move the the next value in the list and either insert it at the back or in front of the next list item
}


int	read_in_the_whole_dir(char *path) {
	DIR *dirp;
	struct stat	*sp;
	struct dirent	*dp;
	t_dir	*head;
	t_dir	*tmp;

	//so here we just loop over the dir and we will build a list over path
	head = NULL;
	tmp = NULL;
	dirp = opendir(path);
	if (dirp == NULL)
		return (1);
	dp = ft_calloc(sizeof(struct dirent), 1);
	if (dp == NULL) {
		closedir(dirp);
		return (1);
	}
	dp = readdir(dirp);
	//if -t then I guess we would do the thing where we set 0
	while (dp) {
		if (dp == NULL) {
			closedir(dirp);
			free(dp);
			ft_printf("dp NULL");
			break ;
		}
		sp = ft_calloc(sizeof(struct stat), 1);
		if (sp == NULL) {
			free(dp);
			closedir(dirp);
			return (1);
		}
		if (stat(dp->d_name, sp)) {
			perror(strerror(errno));
			ft_printf("2 STAT ERROR!!! %s\n", dp->d_name);
			closedir(dirp);
			free(dp);
			free(sp);
			ft_printf("sp error NULL");
			return 1;
		}
		if (head == NULL)
			head = ft_newdirlst(sp, dp);
		else {
			tmp = ft_newdirlst(sp, dp);
			ft_add_back_dirlst(&head, tmp);
		}
		dp = ft_calloc(sizeof(struct dirent), 1);
		if (dp == NULL) {
			closedir(dirp);
			return (1);
		}
		dp = readdir(dirp);
	}
	tmp = head;
	//sort
	//so this sorting algothign works by first 
	//so we take the first node compare it to the one on left
	//if its bigger move it left
	//okay move the thing to the left <- if its bigger then the one on the right
	//interesting... how would this work?

	//start on the left most node compare it to the right one
	// is it bigger 
	// if yes swap palces with right
	// i gues keep doing that till evals to false?
	t_dir	*tmp2 = sort_list(&tmp);
	while (tmp2) {
		//ft_printf("folder name %s\n", tmp2->dp->d_name);
		if (print_l(tmp2->dp, tmp2->sp))
			return 1;
		//ft_printf("folder name %s\n", ctime(&(tmp->sp->st_mtime)));
		//if (test < (long long)tmp->sp->st_mtime) {
		//	test = (long long)tmp->sp->st_mtime;
		//}
		//printf("%lld %lld\n", test, (long long)tmp->sp->st_mtime);
		tmp2 = tmp2->next;
	}
	closedir(dirp);
	return (0);
}

/*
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
					//does this ever increment? should be that no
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
*/

int	main(int argc, char **argv) {
	t_dir	*dir_data;

	dir_data = NULL;
	(void)argc;
	(void)argv;
	(void)dir_data;
	//dir_data = ft_calloc(sizeof(struct s_dir), 1);
	//if (dir_data == null)
	//	return 1;
	//dir_data->next = null;
	return read_in_the_whole_dir(".");
	//read_in_the_whole_dir(argv, dir_data);
}
