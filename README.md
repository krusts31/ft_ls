# ft\_ls

to me it looks like we read in the dir save it to linked list

then we check if we need to sort it by modificatoin time if so do
print the dir and then base if t is present open the one that was modified the last.

if -R is present we just do that till we run out of dirs
if -l is present the we just add a print formaterr


now the questi is if we have sorted just the current dir
if -r ir present we just reverse the order of what is present, I am interested on how that will work with -t


so again it turns out we build a structure first

so there must be some kind of 
```
struct {
}
```

we can sart with cleaning up the code.

and tetesting for failed functions

TODO
-R prints bad
some kind of 	Too many levels of symbolic links:
aaaaand . .. when -l
and -r

## DAMN? 
wow just did you know ls sort stuff alhapbeticaly. after reading the man I found out that this alphabetical stuff depends on the filesystem.

I did not want to handle like `ls -la -R` and `ls -laR`. This project can not be about user input parsing although I find this hard to solve will skip because I am afraid I wount be able to finish it. :D
so I assume there will only be 1 argument by the user and it wil be `-laR` for example but it wont be `-l` `-a` etc it will be just 1 arg with all the flags.

```bash
ft_ls -la
ft_ls -laR
ft_ls -alR . ./path

ft_ls -l -R unexpedted behaviour
```

## notes 

### -R

this would recurse from paths givem


so we need to loop over a directory we read in the data and we link what we need then we would save every envtry. but not yet print it. so its a double link list? meaning that we would.


so it would be here is 1 dir... 
