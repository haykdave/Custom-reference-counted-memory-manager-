# Project Report

# 1 Group name: NullPointerExceptions

## 1.1 Participant list

| Name           | Email                               | Active Dates              |
|----------------|-------------------------------------|---------------------------|
| Ella Servin    | ella.servin.1912@student.uu.se       | 2025-12-03 – 2026-01-13   |
| Emil Nordin    | emil.nordin.3441@student.uu.se       | 2025-12-03 – 2026-01-13   |
| Hannes Höglund | hannes.hoglund.9774@student.uu.se    | 2025-12-03 – 2026-01-13   |
| Hayk Davtyan   | hayk.davtyan.6610@student.uu.se      | 2025-12-03 – 2026-01-13   |
| Teodora Rackov | teodora.rackov.9465@student.uu.se    | 2025-12-03 – 2026-01-13   |
| Tyra Ysberg    | tyra.ysberg.0571@student.uu.se       | 2025-12-03 – 2026-01-13   |


---

# 2 Quantification

This section provides a quantitative overview of the project in order to give context to the qualitative discussions in later sections.

- **Project start date:** 2025-12-03
- **Project end date:**   2026-01-13

- **Number of sprints:**  
The project was planned around five one-week sprints, with the intention of gradually moving from a working prototype to a more robust and well-documented system.

  - Sprint 1 (9/12-15/12): Primary goal of the first sprint was to produce a working version of the program without optimal memory management.  

  - Sprint 2 (16/12 – 23/12): At the start of the second sprint the work from sprint 1 was not fully completed. While continuing to complete the implementation, the team also began exploring and working on memory management concepts. By the end of this sprint/beginning of sprint 3, the main program logic was largely in place, although the memory management solution was still incomplete and under development. 

  - Sprint 3/4 (23/12 – 8/01): These sprints overlapped with the Christmas and New Year break. During this period the team continued working on the project at a reduced pace. The focus was on refining the implementation, developing tests, performing code reviews, and starting the report writing. Work on memory management continued during these sprints but was not yet fully resolved.

  - Sprint 5 (8/01 – 13/01): The final sprint was dedicated to finalizing the project. This included completing the memory management solution, polishing the codebase, finalizing documentation and reports, completing tests, and preparing for the seminar presentation.


- **Total number of new lines of C code written (excluding tests and preexisting code):** approximately 1206
- **Total number of lines of test code:** approximately 623
- **Total number of lines of script code (Makefiles, scripts, etc.):** approximately 144
- **Total number of hours worked by the team:** approximately 269 hours
- **Total number of git commits:** approximately 200
- **Total number of pull requests:** approximately 102
- **Total number of GitHub issues:** 14

---

# 3 Process

## 3.1 Inception

At the start of the project the team decided to work using the Scrum process. The goal was to follow the Scrum principles such as working in sprints and having continuous communication, rather than following the process in a strict or formal way. As the project went on the process became more flexible and the team didn't stick to Scrum as strictly.

The original plan was to hold continuous meetings throughout the project where team members would update each other on what had been completed, what was currently being worked on and what remained to be done. These meetings were also intended to be used to sustain shared agreements, such as following the chosen style guide and maintaining a consistent level of code quality.

A Trello board was set up early in the project with the purpose of supporting task planning, tracking progress, and providing an overview of ongoing and upcoming work. The board was meant to serve as the primary tool for organizing tasks and coordinating work within the team.

During the early phases of the project the plan was to divide the work into pairs, with team members working two and two on different parts of the system. This method was meant to support knowledge sharing, reduce individual workload, and improve code quality through collaboration. Over time, this structure became less strict and work was instead organized in a more flexible way depending on current needs.

Overall, the intended process was to remain flexible while still providing enough structure to support planning, coordination and communication throughout the project.

## 3.2 Implementation

During the projects duration the chosen process was applied in a flexible way. While the team had an initial plan based on weekly sprints and task tracking, the way of working was adjusted over time as the project progressed and as the problems became clearer. 

Some parts of the process were followed more than others such as regular meetings for synchronization and progress updates. These meetings were very effective and helped the team in maintaining a shared understanding of the project state and in addressing issues early. Other parts such as continuous task tracking in Trello were followed less strictly and were partially replaced by more informal coordination through Discord.

Planning was primarily done at the beginning (in sprint 1) with goals defined at a relatively high level. While these plans provided useful direction they were not always followed exactly. Especially when unexpected complexity appeared, most notably in the memory management aspects of the project. Most decisions were typically made alone, however bigger decisions were made through group discussion during meetings and while most decisions were respected, some were revisited as the project evolved.

The Christmas and New Year break came a bit as a challenge because the team had another exam to study for. Availability varied across team members which led to slower progress and more asynchronous work. During this period the focus shifted away from adding new features and instead toward tasks such as documentation, testing and code review. 

If the project were to be restarted, the team would invest more effort early in the project to establish a more stable structure. A significant amount of time was spent dealing with bugs that could likely have been avoided with a stronger initial structure and earlier validation of key components. This would also include handling the file hierachy more carefully and being more consistent in how imports and exports were used between files. Putting more effort into the early phases of the project may have reduced these issues later on.

At the same time, the team would definitely keep the practice of regular meetings, as these turned out to be one of the most useful parts of the process and helped keep everyone on the same page throughout the project.

---

# 4 Use of Tools

**GitHub** was used as the main platform for version control, pull requests and issue tracking. It made collaboration easier and helped the team keep track of changes throughout the project. Pull requests were used to review changes before merging which helped catch issues early and maintain a good overall code quality.

**Trello** was created early in the project to support task planning and provide an overview of ongoing and upcoming work. While it was useful for initial planning, it was not consistently used throughout the project. As the project progressed task coordination increasingly shifted away from Trello. 

**Discord** became the primary communication tool for the team. It was used for quick questions, status updates and informal coordination between meetings. This made it easy to use for everyday communication and quick problem solving.

**Gdb/lldb & Valgrind** was used for debugging and memory analysis. These tools were essential for identifying runtime errors, tracking down segmentation faults and detecting memory leaks. They became more relevant during the later stages of the project when stability and correctness became a priority. 

**ChatGPT & Google search** were used as supporting resources when investigating technical problems, understanding error messages or clarifying unfamiliar concepts. These tools were primarily used to supplement existing knowledge rather than as a replacement for understanding the codebase.

**Google Drive (Documents)** was used for documentation and collaborative writing to draft and review reports. This made it easier for multiple team members to contribute especially during periods with limited availability. 

Overall, the combination of these tools supported both the technical and organizational aspects of the project. While some tools were used more consistently than others, each played a role in enabling collaboration and progress throughout the project.

Looking back, the team would have benefited from using Trello more consistently during the project. Using Trello more actively could have made it easier to keep track of tasks and responsibilities, especially towards the end of the project.

---

# 5 Communication, Cooperation and Coordination

Overall, the team functioned well both socially and organizationally throughout the project. Communication within the team was generally clear and effective which helped maintain a shared understanding of progress, expectations and upcoming tasks. Most communication took place through meetings and discussions primarily using discord.

The only communication with people outside the team was through scheduled meetings with the team's coach. Two meetings were held, one early in the project to discuss the initial plan and design and one closer to the end of the project to review progress and remaining work.

Cooperation and collaboration within the team worked well overall. Team members were open to helping each other when problems arose and discussions were generally constructive. Early in the project collaboration was more structured, while later phases relied more on flexible cooperation depending on current needs, such as debugging, testing or documentation. 

Coordination of technical work and dependencies was primarily handled through meetings and continuous communication. Rather than relying heavily on formal task tracking, the team ensured alignment by regularly discussing ongoing work and potential conflicts. While this approach required active communication, it proved sufficient for managing dependencies and avoiding major integration issues.

Stress and demotivation were not significant problems during the project. No team member appeared to be severely stressed or disengaged. The main external pressures came from an exam in another course and the Christmas and New Year break, which temporarily reduced availability. This affected the team by reducing the development pace during that period and later reestablishing momentum through a series of meetings once regular work resumed.

During the holiday break communication became more asynchronous. The team still remained in contact and continued contributing where possible. After the break, meetings were resumed, which helped the team get back into a common workflow. 

One key lesson learned regarding teamwork is the importance of consistent and open communication. Regular synchronization helped prevent misunderstandings and ensured that issues were addressed early. Another lesson is that flexibility in coordination can work well, provided that communication remains active and inclusive. Finally, the project highlighted the value of maintaining team cohesion during periods of reduced availability, rather than attempting to force unrealistic productivity.

---

# 6 Work Breakdown Structure

The work was divided into five planned sprints, each with defined goals for what should be accomplished during that period. The sprint structure and time planning are described earlier in this report. While the sprints gave a clear structure, the planning within each sprint was kept fairly "high-level" rather than broken down into detailed tasks.

Tasks were primarily identified through discussions during meetings and through ongoing communication within the team. Instead of assigning tasks in advance, team members usually took on tasks based on what they felt comfortable working with and how much time they had available at the moment.

Workload was not always evenly balanced across the team. Some team members contributed more than others during certain phases of the project. This imbalance was largely influenced by differences in time availability, individual strengths, and the nature of the tasks at hand, rather than by deliberate planning decisions. 

Pair programming was used occasionally, particularly when working on more complex parts of the system or when debugging difficult issues. This was done either by working together in person at the same computer or remotely through screen sharing on Discord. While not used consistently throughout the project, pair programming was generally helpful for problem solving and knowledge sharing.

Task size and time requirements were estimated in an informal way, mostly based on previous experience and gut feeling rather than any structured estimation method. Looking back, the team underestimated how long several tasks would take, especially when it came to debugging and memory management. When tasks turned out to be more difficult than expected, they were postponed to later sprints, broken down into smaller parts, or handled by more than one team member.

Overall, the work organization was more flexible than strictly structured. This approach worked reasonably well for the team, but it also highlighted that clearer task ownership and more realistic time estimates would likely improve future projects

### Visualisations

### Time Distribution

![Time distribution across project activities](figures/output.png)

**Figure 1:** Time distribution across project activities.

Figure 1 provides an approximate view of how the total project time was distributed across different activities. The figure was generated with the assistance of ChatGPT and is based on the team’s time logs and overall estimates. A majority of the time was spent on implementation, including debugging and bug fixing, while testing and documentation accounted for smaller but still significant portions of the total effort.

### Planned vs Actual Progress

![Planned vs actual progress (burndown chart)](figures/burndown.png)

**Figure 2:** Comparison between planned work and actual progress across the project sprints.

Figure 2 provides an approximate comparison between the planned progress and the actual progress across the project sprints. While the project started with relatively stable progress, the amount of remaining work increased during the middle sprints as the team encountered unexpected bugs and challenges related to memory management, combined with reduced availability during the Christmas and New Year period. In the final sprint, progress increased significantly, resulting in the completion of the remaining work by the end of the project. This figure was also generated by ChatGPT. 

---

# 7 Reflection

The team is pretty confident that the right thing was implemented. While the core functionality follows the intended goals and specification, some parts of the project instructions were seen as unclear, which made it difficult to fully determine what was expected in all cases. Despite this uncertainty, testing and iterative improvements helped ensure that the implemented solution is largely aligned with the intended purpose. 

- **Process satisfaction (1–7):** 5 
While the process worked well as a starting point and provided useful structure, it was not followed strictly throughout the entire project. Despite this, having a defined process helped guide the work and made coordination easier, even when the team adapted it to better fit the situation.

- **Product satisfaction (1–7):** 5
  The team rates its product satisfaction as 5 out of 7. The product meets the main requirements and demonstrates the core functionality of the project, but there are still areas that could be refined or extended further. Overall, the result is solid, even if it does not feel fully complete in every aspect.

- **Quality assurance satisfaction (1–7):** 5
  Unit tests, integration tests, and the use of tools such as Valgrind helped catch several bugs and increased confidence in the system. Code reviews and GitHub Issues also contributed to identifying and fixing problems early.

  However, testing and quality assurance were strengthened mainly in the later stages of the project, and some issues could likely have been discovered earlier with more extensive testing from the start. Overall, the quality assurance process worked well, but there is room for improvement in future projects.

The team considers its biggest success to be the overall collaboration and communication throughout the project. Regular discussions and consistent use of pull requests helped the team handle complex problems and gradually improve the quality of the system.

The team considers its biggest failure to be underestimating the time and effort required for debugging and memory management, which affected progress during parts of the project. In addition, task tracking tools were not used as consistently as planned. 

---

# 8 Closing Remarks

The project gave the team a better understanding of how software development works in practice beyond writing code. One of the main takeaways was the importance of communication and coordination when working in a larger group. Regular discussions helped keep the project moving forward, even when plans had to be adjusted along the way.

The team also realized how much early design choices and structure affect the later stages of a project. Several issues, especially related to bugs and memory management showed that spending more time early on to build a solid foundation could have prevented problems later. Time estimation proved to be challenging and the project showed how easily tasks can take longer than expected when unexpected problems arise.

Overall, the project showed that flexibility is necessary in real-world development, but that it works best when combined with some structure and planning. The experience will be useful in future projects, particularly when it comes to planning earlier, using tools more consistently and keeping communication clear within the team.