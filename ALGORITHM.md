# Algorithm

## Main Program
1. Start.
2. Load events from `events.txt`. If the file does not exist, create 3 sample events and save them.
3. Set failed attempts = 0.
4. Show the menu and read the choice.
5. Run the chosen option: 1 Display, 2 Login, 3 Add, 4 Search, 5 Summary, 6 Save, 7 Save and Exit.
6. Repeat from step 4 until the choice is 7.
7. Stop.

## Login and Brute-Force Detection
1. If the log is full, stop.
2. Read timestamp, username and password.
3. If the login is correct, set failed = 0 and record a NORMAL event.
4. Otherwise add 1 to failed.
5. If failed >= 3, record a CRITICAL alert, else record a MEDIUM failed-login event.

## Add Event
1. If the log is full, stop.
2. Read timestamp and type.
3. Read severity until it is valid.
4. Read description.
5. If any text field is empty, reject the event, else add it.

## Search
1. Choose severity or keyword and read the search term.
2. Check every event and print the matches.
3. If nothing matches, show a message.

## Summary
1. Set all severity counters to 0.
2. Check every event and increase the matching counter.
3. Print the total and the counters.
