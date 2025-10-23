default:
	gcc -o witchertracker src/*.c 

grade:
	python3 test/grader.py ./witchertracker test-cases
