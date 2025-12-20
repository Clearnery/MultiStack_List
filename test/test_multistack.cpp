#include"multistack.h"
#include <string>
#include <vector>
#include <gtest.h>
#include <fstream>
#include <sstream>



TEST(TMultistackTest, StackCreationAndDeletion) 
{
    TMultistack<int> ms;

    
    ms.CreateStack(); 
    EXPECT_EQ(ms.GetLen(), 2);

    ms.CreateStack(); 
    EXPECT_EQ(ms.GetLen(), 3);

    
    EXPECT_EQ(ms.GetStackSize(0), 0);
    EXPECT_EQ(ms.GetStackSize(1), 0);
    EXPECT_EQ(ms.GetStackSize(2), 0);
}


TEST(TMultistackTest, PushAndPopOperations) 
{
    TMultistack<int> ms;
    ms.CreateStack(); 

    
    ms.Push(10, 0);
    ms.Push(20, 0);
    ms.Push(30, 0);

    ms.Push(100, 1);
    ms.Push(200, 1);

    
    EXPECT_EQ(ms.GetStackSize(0), 3);
    EXPECT_EQ(ms.GetStackSize(1), 2);

    
    EXPECT_EQ(ms.Pop(0), 30);
    EXPECT_EQ(ms.Pop(0), 20);
    EXPECT_EQ(ms.Pop(0), 10);

    EXPECT_EQ(ms.Pop(1), 200);
    EXPECT_EQ(ms.Pop(1), 100);

    
    EXPECT_TRUE(ms.IsStackEmpty(0));
    EXPECT_TRUE(ms.IsStackEmpty(1));
    EXPECT_EQ(ms.GetStackSize(0), 0);
    EXPECT_EQ(ms.GetStackSize(1), 0);
}


TEST(TMultistackTest, ExceptionHandling) 
{
    TMultistack<int> ms;

    
    EXPECT_THROW(ms.Push(10, 5), std::out_of_range);
    EXPECT_THROW(ms.Pop(5), std::out_of_range);
    EXPECT_THROW(ms.GetStackSize(5), std::out_of_range);
    EXPECT_THROW(ms.IsStackEmpty(5), std::out_of_range);

    
    ms.Push(10, 0);
    ms.Pop(0);
    EXPECT_THROW(ms.Pop(0), std::out_of_range); 
}


TEST(TMultistackTest, ComparisonOperators) 
{
    TMultistack<int> ms1;
    TMultistack<int> ms2;

    
    EXPECT_TRUE(ms1 == ms2);
    EXPECT_FALSE(ms1 != ms2);

    
    ms1.Push(10, 0);
    ms1.Push(20, 0);

    ms2.Push(10, 0);
    ms2.Push(20, 0);

    EXPECT_TRUE(ms1 == ms2);
    EXPECT_FALSE(ms1 != ms2);

    
    ms1.Push(30, 0);
    EXPECT_FALSE(ms1 == ms2);
    EXPECT_TRUE(ms1 != ms2);

    
    ms1.CreateStack();
    EXPECT_FALSE(ms1 == ms2);
    EXPECT_TRUE(ms1 != ms2);
}




TEST(TMultistackTest, StackIndependence) 
{
    TMultistack<int> ms;
    ms.CreateStack(); 

    
    ms.Push(1, 0);
    ms.Push(2, 0);
    ms.Push(3, 0);

    
    ms.Push(100, 1);
    ms.Push(200, 1);

    EXPECT_EQ(ms.Pop(0), 3);
    EXPECT_EQ(ms.Pop(0), 2);

   
    EXPECT_EQ(ms.GetStackSize(1), 2);
    EXPECT_EQ(ms.Pop(1), 200); 

  
    EXPECT_EQ(ms.Pop(0), 1);
    EXPECT_TRUE(ms.IsStackEmpty(0));


    EXPECT_FALSE(ms.IsStackEmpty(1));
    EXPECT_EQ(ms.Pop(1), 100);
}

TEST(TMultistackTest, GetStackMethod) 
{
    TMultistack<int> ms;
    ms.Push(10, 0);
    ms.Push(20, 0);

    
    TList<int>& stack = ms.GetStack(0);
    EXPECT_EQ(stack.getSize(), 2);

   
    stack.PushBack(30);
    EXPECT_EQ(ms.GetStackSize(0), 3);
    EXPECT_EQ(ms.Pop(0), 30);

    
    EXPECT_THROW(ms.GetStack(5), std::out_of_range);
}


TEST(TMultistackTest, DifferentDataTypes) 
{
   
    TMultistack<int> intMs;
    intMs.Push(42, 0);
    EXPECT_EQ(intMs.Pop(0), 42);

   
    TMultistack<double> doubleMs;
    doubleMs.Push(3.14, 0);
    EXPECT_DOUBLE_EQ(doubleMs.Pop(0), 3.14);

 
    TMultistack<std::string> stringMs;
    stringMs.Push("hello", 0);
    stringMs.Push("world", 0);
    EXPECT_EQ(stringMs.Pop(0), "world");
    EXPECT_EQ(stringMs.Pop(0), "hello");
}


TEST(TMultistackTest, StressTest) 
{
    TMultistack<int> ms;

 
    for (int i = 0; i < 10; i++) 
    {
        ms.CreateStack();
    }
    EXPECT_EQ(ms.GetLen(), 11); 

    
    for (int stackIdx = 0; stackIdx < ms.GetLen(); stackIdx++) 
    {
        for (int i = 0; i < 100; i++) {
            ms.Push(stackIdx * 1000 + i, stackIdx);
        }
    }

 
    for (int stackIdx = 0; stackIdx < ms.GetLen(); stackIdx++) 
    {
        EXPECT_EQ(ms.GetStackSize(stackIdx), 100);
    }

 
    for (int stackIdx = ms.GetLen() - 1; stackIdx >= 0; stackIdx--) 
    {
        for (int i = 99; i >= 0; i--) {
            int expected = stackIdx * 1000 + i;
            int actual = ms.Pop(stackIdx);
            EXPECT_EQ(actual, expected);
        }
        EXPECT_TRUE(ms.IsStackEmpty(stackIdx));
    }
}


TEST(TMultistackTest, DeepCopyTest) 
{
    TMultistack<int> ms1;

  
    ms1.CreateStack(); 
    ms1.CreateStack(); 
    ms1.CreateStack(); 

    ms1.Push(1, 0);
    ms1.Push(2, 0);

    ms1.Push(10, 1);

    ms1.Push(100, 2);
    ms1.Push(200, 2);
    ms1.Push(300, 2);
    ms1.Push(400, 2);


    TMultistack<int> ms2(ms1);

 
    ms1.Pop(0);
    ms1.Pop(2);

 
    EXPECT_EQ(ms2.GetStackSize(0), 2);
    EXPECT_EQ(ms2.GetStackSize(1), 1);
    EXPECT_EQ(ms2.GetStackSize(2), 4);
    EXPECT_EQ(ms2.Pop(2), 400);
    EXPECT_EQ(ms2.Pop(2), 300);
}


TEST(TMultistackTest, EmptyState) 
{
    TMultistack<int> ms;

    EXPECT_FALSE(ms.IsEmpty());
    EXPECT_EQ(ms.GetLen(), 1);


    EXPECT_TRUE(ms.IsStackEmpty(0));
    EXPECT_EQ(ms.GetStackSize(0), 0);

    ms.Push(10, 0);
    EXPECT_FALSE(ms.IsStackEmpty(0));

    ms.Pop(0);
    EXPECT_TRUE(ms.IsStackEmpty(0));
}