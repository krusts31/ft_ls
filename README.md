# ft\_ls


## TODO

we need to go thorugh the read\_read functoin and then .

o sanak

ls -lt

ielasi konkreto mapi
tad saskiro to izprinte un tad dodie ieksa tuvakaja mape ar jaunako access time.

to me it looks like we read in the dir save it to linked list




then we check if we need to sort it by modificatoin time if so do
print the dir and then base if t is present open the one that was modified the last.

if -R is present we just do that till we run out of dirs
if -l is present the we just add a print formaterr


now the questi is if we have sorted just the current dir
if -r ir present we just reverse the order of what is present, I am interested on how that will work with -t


so again it turns out we build a structure first

so there must be some kind of 

what is to note about this is that this sorting only take affect in the conext of the dir!

so if i have -t maning hey open this dir sort by time and if -R is there then open the newset on in the present dir and do the same going up. but if I add -r it blows up in my head.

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
