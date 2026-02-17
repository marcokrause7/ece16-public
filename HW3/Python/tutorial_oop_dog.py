class Dog():
  name = ""
  age = 0
  __breed = None
  def __init__(self, dog_name, dog_age, dog_breed):
    self.name = dog_name
    self.age = dog_age
    self.__breed = dog_breed

scout = Dog("Scout", 2, "Belgian Malinois")
print(scout) # <__main__.Dog object at 0x1029db1a0> This is representing the module name(main), the class, and the memory address of the object
print(scout.name) # prints "name" attribute of the "Dog" class instance, "scout"
print(scout.age) # prints "age" attribute of the "Dog" class instance, "scout"
print(scout.__breed) # this is a protected attribute that is intended to be hidden from external access. This is a privacy feature of OOP

