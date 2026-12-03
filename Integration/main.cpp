#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <climits>

#include "SLList.h"
#include "Priority_Q.h"   
#include "User_Management.h"
#include "Request.h"

//static bool registerStudent(const string& name, const string& email);
Student* newStudent()
{
    string name;
    string email;

    bool valid = false;
    while(!valid)
    {
        cout << "\nWhat is your name? ";
        cin >> name;
        cout << "\nWhat is your email? ";
        cin >> email;
            
        valid = Person::registerStudent(name, email);

        cout << endl;
    }

    return (Student*)Person::find(email);
}
Tutor* newTutor()
{
    string name;
    string email;
    vector<string> subjects;
    string subject;
    string tempChoice;

    bool valid = false;
    while(!valid)
    {
        cout << "\nWhat is your name? ";
        cin >> name;
        cout << "\nWhat is your email? ";
        cin >> email;

		cin.ignore();
        cout << "\nEnter comma-separated subjects: ";
        getline(cin, tempChoice);

        stringstream ss(tempChoice);

        while (getline(ss, subject, ',')) {
            subjects.push_back(subject);
        }

        valid = Person::registerTutor(name,email,subjects);
    }

    return (Tutor*)Person::find(email);
}

void addSubject_main(Tutor* ref)
{
    string subject;
    
    cout << "\nName of the subject you want to add: ";
    cin >> subject;

    ref->addSubject(subject);
}

Request* makeRequest(Student* ref)
{
    string subject;
    string desc;
    int urgency;
	string tempChoice;

    cout << "\nWhat subject do you need tutoring in? ";
    cin >> subject;

	cin.ignore();
    cout << "\nGive a short description (one line only): ";
    getline(cin,desc);

    bool valid = false;
    while(!valid)
    {
		valid = true;

		cout << "\nWhat urgency level?\n1. low\n2. medium\n3. high\n\nResponse: ";
		cin >> tempChoice;

		if (tempChoice == "1")
		{
			urgency = 0;
		}
		else if (tempChoice == "2")
		{
			urgency = 1;
		}
		else if (tempChoice == "3")
		{
			urgency = 2;
		}
		else
		{
			valid = false;
		}
    }
    
	return new Request(ref, subject, desc, (Request::UrgencyLevel)urgency);
}

void closeReq(Request* ref)
{
	string tempChoice;
	int selec;

	bool valid = false;
	while(!valid)
	{
		valid = true;
		cout << "\nWhat rating would you give to " << ref->match << " (1-5)? ";
		cin >> tempChoice;
		selec = tempChoice[0] - '0';
	
		if (selec > 0 && selec <= 5)
		{
			ref->complete(selec);
		}
		else
		{
			valid = false;
		}
	}
}

int main()
{
    enum Status {posted, pending, matched, completed};
    enum UrgencyLevel {low, medium, high};
   
    Priority_Q<Tutor*> tutorPool;
    Priority_Q<Request*> unprocReqs;
    SLList<Request*> matchedReqs;
	SLList<Request*> unmatchedReqs;

	bool quit = false;
    while (!quit)
    {
		DLLNode<Request*>* tempUnPReq = unprocReqs.getHead();
		while (tempUnPReq != nullptr)
		{
			if (tempUnPReq->info->makeMatch(&tutorPool))
			{
				matchedReqs.addToHead(unprocReqs.pop());
			}
			else
			{
				unmatchedReqs.addToHead(unprocReqs.pop());
			}
			
			tempUnPReq = unprocReqs.getHead();
		}

		SLLNode<Request*>* tempUnMReq = unmatchedReqs.getHead();
		while (tempUnMReq != nullptr)
		{
			unprocReqs.push(unmatchedReqs.deleteFromHead());

			tempUnMReq = unmatchedReqs.getHead();
		}

		bool isStudent;
		bool valid = false;
		string tempChoice;
		while(!valid) //------------------------------------------------ STUDENT vs TUTOR ----------------------------------------------------------
		{
			valid = true;

			cout << "\nAre you a:\n1. Student\n2. Tutor\n3. Quit\n\nResponse: ";
			cin >> tempChoice;

			if (tempChoice == "1")
			{
				isStudent = true;
			}
			else if (tempChoice == "2")
			{
				isStudent = false;
			}
			else if (tempChoice == "3")
			{
				quit = true;
			}
			else
			{
				valid = false;
			}
		}

		if(quit){break;}

		bool isSignUp;
		bool back = false;
		valid = false;

		cout << endl;

		while(!valid) //------------------------------------------------ SIGNUP vs SIGNIN ----------------------------------------------------------
		{
			valid = true;
			back = false;

        	cout << "\nSelect an option\n1. Sign up\n2. Sign in\n3. Back\n\nResponse: ";
			cin >> tempChoice;

			if (tempChoice == "1")
			{
			    isSignUp = true;
			}
			else if (tempChoice == "2")
			{
				isSignUp = false;
			}
			else if (tempChoice == "3")
			{
				isSignUp = false;
				back = true;
			}
			else
			{
				valid = false;
			}
		}

		if (isSignUp && !back)
		{
			if (isStudent)
			{
				newStudent();
			}
			else
			{
				tutorPool.push(newTutor());
			}
		}
		else if (!back)
		{
			string email;
			if (isStudent) //------------------------------------------------ STUDENT SIGN-IN ----------------------------------------------------------
			{
				Student* ref;

				valid = false;
				while (!valid)
				{
					valid = true;

					cout << "\nEnter your email (type \"back\" to go back): ";
					cin >> email;

					if (email != "back")
					{
						ref = (Student*)(Person::find(email));

						if (ref == nullptr)
						{
							valid = false;
						}
					}
					else
					{
						back = true;
					}
				}

				if (!back)
				{
					SLLNode<Request*>* tempReq = matchedReqs.getHead(); //------------------------------------------------ DISPLAY REQUESTS ----------------------------------------------------------
					
					cout << endl;

					int index = 0;
					while (tempReq != nullptr)
					{
						if (tempReq->info->quester == ref)
						{
							cout << "---------- request " << index << " ----------" << endl;
							cout << " student : " << tempReq->info->quester->name << endl;
							cout << " subject : " << tempReq->info->subject << endl;
							cout << " desc.   : " << tempReq->info->desc << endl;
							cout << " status  : ";
							switch ((int)(tempReq->info->currStatus))
							{
								case 0:
									cout << "posted";
									break;
								case 1:
									cout << "pending";
									break;
								case 2:
									cout << "matched";
									break;
								case 3:
									cout << "completed";
									break;
							}
							cout << endl;
							cout << " tutor   : " << ((tempReq->info->currStatus > (Request::Status)(posted))? tempReq->info->match->name : "none") << endl << endl;

							index++;
						}

						tempReq = tempReq->next;
					}

					DLLNode<Request*>* tempUnReq = unprocReqs.getHead();
					while (tempUnReq != nullptr)
					{
						if (tempUnReq->info->quester == ref)
						{
							cout << "---------- request " << index << " ----------" << endl;
							cout << " student : " << tempUnReq->info->quester->name << endl;
							cout << " subject : " << tempUnReq->info->subject << endl;
							cout << " desc.   : " << tempUnReq->info->desc << endl;
							cout << " status  : ";
							switch ((int)(tempUnReq->info->currStatus))
							{
								case 0:
									cout << "posted";
									break;
								case 1:
									cout << "pending";
									break;
								case 2:
									cout << "matched";
									break;
								case 3:
									cout << "completed";
									break;
							}
							cout << endl;
							cout << " tutor   : " << ((tempUnReq->info->currStatus > (Request::Status)(posted))? tempUnReq->info->match->name : "none") << endl << endl;

							index++;
						}

						tempUnReq = tempUnReq->next;
					}


					bool choice;

					valid = false;
					while (!valid) //------------------------------------------------ STUDENT MENU ----------------------------------------------------------
					{
						valid = true;

						cout << "\nWould you like to:\n1. Make a request\n2. Close a request\n3. Back\n\nResponse: ";
						cin >> tempChoice;

						if (tempChoice == "1")
						{
							unprocReqs.push(makeRequest(ref));
						}
						else if (tempChoice == "2")
						{
							int closeSelec;
						   valid = false;
					      while (!valid) //------------------------------------------------ CLOSE REQUEST ----------------------------------------------------------
					      {
								valid = true;

								cout << "\nWhich request would you like to close (type \"back\" to go back)? ";
								cin >> tempChoice;

								if(tempChoice == "back")
								{
									back = true;
									break;
								}

								closeSelec = tempChoice[0] -'0';
								if (closeSelec >= 0 && closeSelec < index)
								{
									bool succ = false;
									index = 0;
									SLLNode<Request*>* tempReq = matchedReqs.getHead();
									while (tempReq != nullptr)
									{
										if (tempReq->info->quester == ref)
										{
											if (index == closeSelec && (int)(tempReq->info->currStatus) < 3)
											{
												succ = true;
												closeReq(tempReq->info);
												break;
											}
											index++;
										}
										

										tempReq = tempReq->next;
									}
									
									DLLNode<Request*>* tempUnReq = unprocReqs.getHead();
									while (tempUnReq != nullptr)
									{
										if (tempUnReq->info->quester == ref)
										{
											if (index == closeSelec)
											{
												succ = true;
												closeReq(tempUnReq->info);
												break;
											}
											index++;
										}

										tempUnReq = tempUnReq->next;
									}
									
									if (!succ)
									{
										valid = false;
									}
								}
								else
								{
									valid = false;
								}
							}
						}
						else if (tempChoice == "back")
						{
							back = true;
							break;
						}
					}
				}
			}
			else //------------------------------------------------ TUTOR SIGN-IN ----------------------------------------------------------
			{
				Tutor* ref;
				
				valid = false;
				while (!valid)
				{
					valid = true;

					cout << "\nEnter your email (type \"back\" to go back): ";
					cin >> email;

					if (email != "back")
					{
						ref = (Tutor*)(Person::find(email));

						if (ref == nullptr)
						{
							valid = false;
						}
					}
					else
					{
						back = true;
					}
				}

				if(!back)
				{


					
					valid = false;
					while (!valid)
					{
						valid = true;

						cout << "\nWould you like to: \n1. Add a subject\n2. Manage requests\n3. Back\n\nResponse: ";
						cin >> tempChoice;

						if (tempChoice == "1")
						{
							addSubject_main(ref);
							back = true;
						}
						else if (tempChoice == "2")
						{
							
						}
						else if (tempChoice == "3")
						{
							back = true;
						}
						else
						{
							valid = false;
						}
					}

					if (!back)
					{
					
						SLLNode<Request*>* tempReq = matchedReqs.getHead(); //------------------------------------------------ DISPLAY REQUESTS ----------------------------------------------------------
						
						cout << endl;

						int index = 0;
						while (tempReq != nullptr)
						{
							if (tempReq->info->match == ref)
							{
								cout << "---------- request " << index << " ----------" << endl;
								cout << " student : " << tempReq->info->quester->name << endl;
								cout << " subject : " << tempReq->info->subject << endl;
								cout << " desc.   : " << tempReq->info->desc << endl;
								cout << " status  : ";
								switch ((int)(tempReq->info->currStatus))
								{
									case 0:
										cout << "posted";
										break;
									case 1:
										cout << "pending";
										break;
									case 2:
										cout << "matched";
										break;
									case 3:
										cout << "completed";
										break;
								}
								cout << endl;
								cout << " tutor   : " << ((tempReq->info->currStatus > (Request::Status)(posted))? tempReq->info->match->name : "none") << endl << endl;

								index++;
							}

							tempReq = tempReq->next;
						}

						int selec;
						valid = false;
						while (!valid) //------------------------------------------------ ACCEPT REQUEST ----------------------------------------------------------
						{
							valid = true;

							cout << "\nPick a request (type \"back\" to go back): ";
							cin >> tempChoice;

							if (tempChoice == "back")
							{
								back = true;
								break;
							}

							selec = tempChoice[0] - '0';
							if (selec >= 0 and selec < index)
							{
								
								Request* reqRef;
								index = 0;
								SLLNode<Request*>* tempReq = matchedReqs.getHead();
								while (index < selec)
								{
									if (tempReq->info->match == ref)
									{
										index++;
									}

									tempReq = tempReq->next;
								}
								reqRef = tempReq->info;
								
								valid = false;
								while (!valid) //------------------------------------------------ MANAGE REQUEST ----------------------------------------------------------
								{
									valid = true;
								
									cout << "\nWould you like to:\n1. Accept\n2. Reject\n3. Close\n4. Back\n\nResponse: ";
									cin >> tempChoice;

									if (tempChoice == "1")
									{
										reqRef->acceptProposal();
									}
									else if (tempChoice == "2")
									{
										reqRef->denyProposal();
									}
									else if (tempChoice == "3")
									{
										if(reqRef->currStatus == 2)
										{
											reqRef->complete(ref->aveRating());
										}
									}
									else if (tempChoice == "4")
									{
										back = true;
										break;
									}
									else
									{
										valid = false;
									}
								}
							}
							else
							{
								cout << tempChoice[0] - '0';
								valid = false;
							}
						}
					}
				}
			}
		}	
	}
   
   return 0;
}
