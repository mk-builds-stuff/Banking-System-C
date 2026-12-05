out: validateInput.o addAccount.o search.o update.o transactions.o delete.o print.o save.o bank.o
	cc validateInput.c addAccount.c search.c update.c transactions.c delete.c print.c save.c bank.c -o out

validateInput.o: validateInput.c
	cc -c validateInput.c
addAccount.o: addAccount.c
	cc -c addAccount.c
search.o: search.c
	cc -c search.c
update.o: update.c
	cc -c update.c
transactions.o: transactions.c
	cc -c transactions.c
delete.o: delete.c
	cc -c delete.c
print.o: print.c
	cc -c print.c
save.o: save.c
	cc -c save.c
bank.o: bank.c
	cc -c bank.c
