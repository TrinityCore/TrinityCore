# Contributing

So, you want to contribute? Great!  
Contributing is not only about creating fixes, but also reporting bugs. Before reporting a bug, please make sure to use the latest core and database revision.  


Issues
======

Read [this](https://trinitycore.info/contributing/the-issuetracker-and-you) before creating a ticket.  
If you have problems with TrinityCore installation, read [this](https://trinitycore.info/install/Core-Installation).

Mandatory things when creating a ticket:  
========================================

- Branch  
- commit hash (if you get something like TrinityCore rev. unknown 1970-01-01 00:00:00 +0000 (Archived branch) (Win64, Release), please clone repository instead downloading the source code.  
- entries of affected creatures / items / quests with a link to the relevant Wowhead page.  
- clear title and description of the bug - Please write issue descriptions in English whenever possible. If English isn't your primary language, you may include the original description alongside an English translation.

When reporting a crash, you MUST compile in debug mode because release dumps are useless (not enough information)

We sugest the title and body to have the next style:

DB/Quest: The Light of Dawn

3.3.5 branch  
hash 273b004df0407904a98c8d6b66446a01d860dbd7  
The quest "The Light of Dawn" https://www.wowhead.com/quest=12801/the-light-of-dawn sometimes cannot be completed (no credit given at the end of the fight).

Creating Pull Requests:
=======================

1. Fork it.
2. Create a branch (`git checkout -b fixes`) (Note: fixes is an arbitrary name, choose whatever you want here)
3. Commit your changes (`git commit -am "Added Snarkdown"`)
4. Push to the branch (`git push origin fixes`)
5. Open a Pull Request


When creating patches read:
- [TrinityCore Development Standards](https://trinitycore.atlassian.net/wiki/spaces/tc/pages/2130103/C+Development+Standards)
- [WDB Fields](https://trinitycore.atlassian.net/wiki/spaces/tc/pages/2130093/WDB+Fields)
- [Git Squash](https://ariejan.net/2011/07/05/git-squash-your-latests-commits-into-one/)


We suggest that you create one branch for each C++ based fix: this will allow you to create more fixes without having to wait for your pull request to be merged.  
For the SQL files coming with C++ based fixes the naming schema is `YYYY_MM_DD_i_database.sql`, where `YYYY_MM_DD` is the date of the fix, `i_database` is the *ith* sql created that day for `database`.  
When doing changes to `auth` or `characters` database remember to update the base files (`/sql/base/*`).  
For SQL only fixes, you may just [create a ticket](https://github.com/TrinityCore/TrinityCore/issues/new?template=sql_fix.yml).
Since it's very unlikely that your Pull Request will be merged on the day that you open it, please name the files with an impossible date to avoid merging issues ie: 2030_13_32_00_world.sql

Wiki
====

The wiki is located at [https://trinitycore.info](https://trinitycore.info).

You are welcome to create an account and help us improve and extend the wiki.


Requirements
============


Software requirements are available in the [wiki](https://trinitycore.info/install/requirements) for
Windows, Linux and Mac OS.


If you choose Linux, we recommend to use Debian 13, since it's the Linux that we use to test compilations.
