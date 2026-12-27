CREATE FILE fileOutput.txt;

MARKBOOKS;

CREATE MARKSHEET students({
"student_id":"str",
"student_name":"str",
"quiz1":"int",
"quiz2":"int"
});

MARKSHEETS;

INSERT INTO students LOC 1 SET ["001","Ali",80,90];

INSERT INTO students LOC 2 SET ["002","John",75,85];

INSERT INTO students LOC 3 SET ["002","LOL",95,88];


PRINT students;
