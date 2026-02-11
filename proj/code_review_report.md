# Code Review Report

This report describes how code reviews were used during the project and reflects on how this approach compares to earlier code review experiences in the course.

---

## Continuous Code Review During the Project

Code reviews were done continuously throughout the project. Changes were checked with the help of pull requests on GitHub, where another team member went through the modifications before they were merged into the dev branch. Reviews were often done on bug fixes, improvements, and further development of the code. 

This differed a bit from earlier parts of the course, where code reviews were primarily done during goal P45/P46 and followed a predefined checklist, and where reviews were performed on other coursemates code. In this project, code reviews were instead necessary to understand how changes could affect an existing codebase.

---

## Code Reviews Before Committing

Code reviews before merging had a mostly positive impact on the development of the project. They gave the team an opportunity to discover possible errors before merging, which could have eventually led to more complex problems in the codebase. In some cases, especially when the changes were small, code reviews could feel like extra work. However, in most situations they were beneficial, as they improved code quality and helped the team better understand each other's changes.

---

## Review Process and Structure

During code reviews no formal checklist or review procedure was used, unlike earlier moments in the course such as P45 and P46. Instead, the team focused on whether the changes followed the agreed-upon style guide (GNU style) and whether more complex parts of the code were clearly explained through comments.

The reviewers also paid attention to readability, correctness and whether the changes made sense in the context of the existing code. This approach worked reasonably well for the team, as it kept reviews lightweight while still catching common issues and maintaining a consistent coding style.

---

## GitHub Support for Code Reviews

GitHub's pull request tool was a big help during code reviews. Primarily the reviewers could easily see what had been changed, added or removed thanks to the color-coded diffs provided by GitHub. This made it easier to understand changes at a glance and to spot potential issues.

It was also helpful for the person who created the pull request, because they could easily see whether the PR (pull request) got accepted or declined, along with feedback on what should be fixed or what was done well. Overall, these features supported the review process effectively and made code reviews much more efficient.

---

## Pull Request Experience

Pull requests were always reviewed before being merged and merges were handled by a team member other than the one who created the pull request. Before accepting a pull request the reviewer carefully went through all the changed files and left comments if something looked good or needed improvement.

Some pull requests were sent back for changes. This typically happened when a pull request contained too many code line changes at once or when parts of the code could be improved. In that case it was often better to split the changes into smaller parts or change the implementation before merging.

Pull requests were usually not open for a long time. In most cases they were reviewed and merged within the same day or by the next day. When a pull request was created the team notified each other through Discord and someone reviewed it as soon as they had time.

All team members followed the same pull request workflow and over the course of the project the team created more than 100 pull requests (approximately). This helped keep the process consistent and made collaboration smoother throughout the project.

In addition to pull requests the team used GitHub's issue tracker to keep track of bugs and problems discovered during development and testing. Issues were used to describe the problem and discuss possible solutions. In most cases the issues were connected to pull requests, which helped link reported problems directly to the corresponding fixes.

---

## Reflection and Lessons Learned

Overall, the use of code reviews worked well during the project. Reviewing changes through pull requests helped improve code quality and made it easier to catch mistakes early. It also encouraged discussions about how things were implemented and helped team members stay familiar with different parts of the codebase.

One thing that worked particularly well was the consistent use of pull requests and reviews by all team members. Compared to earlier phases of the course, such as P45 and P46, where code reviews followed a checklist and were performed on other students code. The reviews in this project felt more practical and close to real-world development. Reviewing changes to an existing codebase required more context and responsibility, which made the process more meaningful.

If the project were to be restarted, the team would keep the use of pull requests and regular code reviews as a core part of the workflow. However, the team would consider using a lightweight checklist to make reviews more consistent, especially for larger changes. Earlier and more frequent reviews could also help reduce integration issues later in the project. The team would also aim to use the GitHub issue tracker more consistently to document problems.