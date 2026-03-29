INSERT INTO items(value) VALUES('first');
INSERT INTO items(value) VALUES('second');

SELECT clock_timestamp(), pg_sleep(30), clock_timestamp();
